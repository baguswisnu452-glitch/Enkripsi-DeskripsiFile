#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define KUNCI_XOR 0xAB 

void enkripsiFile(const char *namaFile) {
    FILE *fp = fopen(namaFile, "rb");
    if (!fp) {
        printf("Error: File '%s' tidak ditemukan.\n", namaFile);
        return;
    }

    fseek(fp, 0, SEEK_END);
    long ukuran = ftell(fp);
    rewind(fp);

    if (ukuran == 0) {
        printf("Error: File kosong.\n");
        fclose(fp);
        return;
    }

    unsigned char *buffer = (unsigned char *)malloc(ukuran);
    if (!buffer) {
        printf("Error: Gagal alokasi memori.\n");
        fclose(fp);
        return;
    }
    fread(buffer, 1, ukuran, fp);
    fclose(fp);

    uint32_t checksumHitung = 0;
    for (long i = 0; i < ukuran; i++) {
        // Melakukan XOR berulang-ulang per byte dimasukkan ke checksum 32-bit
        checksumHitung ^= (buffer[i] << ((i % 4) * 8));
    }

    for (long i = 0; i < ukuran; i++) {
        buffer[i] ^= KUNCI_XOR;
    }

    fp = fopen(namaFile, "wb");
    if (!fp) {
        printf("Error: Gagal membuka file untuk ditulis.\n");
        free(buffer);
        return;
    }
    fwrite(buffer, 1, ukuran, fp);
    fwrite(&checksumHitung, sizeof(uint32_t), 1, fp); 
    fclose(fp);
    free(buffer);

    printf("Enkripsi selesai! File '%s' berhasil diacak.\n", namaFile);
    printf("Checksum 32-bit disimpan: 0x%08X\n", checksumHitung);
}

void dekripsiFile(const char *namaFile) {
    FILE *fp = fopen(namaFile, "rb");
    if (!fp) {
        printf("Error: File '%s' tidak ditemukan.\n", namaFile);
        return;
    }

    fseek(fp, 0, SEEK_END);
    long ukuran = ftell(fp);
    rewind(fp);

    if (ukuran <= (long)sizeof(uint32_t)) {
        printf("Error: File terlalu kecil atau corrupt.\n");
        fclose(fp);
        return;
    }

    long ukuranData = ukuran - sizeof(uint32_t);
    unsigned char *buffer = (unsigned char *)malloc(ukuranData);
    uint32_t checksumTersimpan = 0;

    if (!buffer) {
        printf("Error: Gagal alokasi memori.\n");
        fclose(fp);
        return;
    }

    fread(buffer, 1, ukuranData, fp);
    fread(&checksumTersimpan, sizeof(uint32_t), 1, fp); // Ambil 4 bait dibelakang
    fclose(fp);

    for (long i = 0; i < ukuranData; i++) {
        buffer[i] ^= KUNCI_XOR;
    }

    uint32_t checksumHitung = 0;
    for (long i = 0; i < ukuranData; i++) {
        checksumHitung ^= (buffer[i] << ((i % 4) * 8));
    }

    if (checksumHitung != checksumTersimpan) {
        printf("Dekripsi GAGAL! File CORRUPT atau diubah.\n");
        printf("Tersimpan: 0x%08X | Dihitung: 0x%08X\n", checksumTersimpan, checksumHitung);
        free(buffer);
        return;
    }

    fp = fopen(namaFile, "wb");
    if (!fp) {
        printf("Error: Gagal menulis file.\n");
        free(buffer);
        return;
    }
    fwrite(buffer, 1, ukuranData, fp);
    fclose(fp);
    free(buffer);

    printf("Dekripsi berhasil! File '%s' valid dan telah dikembalikan.\n", namaFile);
}

void bagiFile(const char *namaFile, long ukuranBagian) {
    FILE *fp = fopen(namaFile, "rb");
    if (!fp) {
        printf("Error: File '%s' tidak ditemukan.\n", namaFile);
        return;
    }

    fseek(fp, 0, SEEK_END);
    long ukuranTotal = ftell(fp);
    rewind(fp);

    char namaBase[256] = {0};
    char ekstensi[64]  = {0};
    const char *titik  = strrchr(namaFile, '.');
    if (titik) {
        strncpy(namaBase, namaFile, titik - namaFile);
        strcpy(ekstensi, titik);
    } else {
        strcpy(namaBase, namaFile);
    }

    unsigned char *buffer = (unsigned char *)malloc(ukuranBagian);
    if (!buffer) {
        printf("Error: Gagal alokasi memori.\n");
        fclose(fp);
        return;
    }

    int bagian = 1;
    long totalDibaca = 0;
    while (totalDibaca < ukuranTotal) {
        long dibaca = fread(buffer, 1, ukuranBagian, fp);
        if (dibaca == 0) break;

        char namaOutput[320];
        snprintf(namaOutput, sizeof(namaOutput), "%s %d%s", namaBase, bagian, ekstensi);

        FILE *fpOut = fopen(namaOutput, "wb");
        if (!fpOut) {
            printf("Error: Gagal membuat file '%s'.\n", namaOutput);
            break;
        }
        fwrite(buffer, 1, dibaca, fpOut);
        fclose(fpOut);
        printf("Bagian %d: '%s' (%ld bytes)\n", bagian, namaOutput, dibaca);

        totalDibaca += dibaca;
        bagian++;
    }

    fclose(fp);
    free(buffer);
    printf("Selesai! File dibagi menjadi %d bagian.\n", bagian - 1);
}

void gabungFile(const char *namaFileOutput) {
    char namaBase[256] = {0};
    char ekstensi[64]  = {0};
    const char *titik  = strrchr(namaFileOutput, '.');
    if (titik) {
        strncpy(namaBase, namaFileOutput, titik - namaFileOutput);
        strcpy(ekstensi, titik);
    } else {
        strcpy(namaBase, namaFileOutput);
    }

    FILE *fpOut = fopen(namaFileOutput, "wb");
    if (!fpOut) {
        printf("Error: Gagal membuat file output '%s'.\n", namaFileOutput);
        return;
    }

    int bagian = 1;
    int ditemukan = 0;
    unsigned char buffer[4096];

    while (1) {
        char namaInput[320];
        snprintf(namaInput, sizeof(namaInput), "%s %d%s", namaBase, bagian, ekstensi);

        FILE *fpIn = fopen(namaInput, "rb");
        if (!fpIn) break;

        ditemukan = 1;
        long dibaca;
        while ((dibaca = fread(buffer, 1, sizeof(buffer), fpIn)) > 0) {
            fwrite(buffer, 1, dibaca, fpOut);
        }
        fclose(fpIn);
        remove(namaInput); 
        printf("Bagian %d digabung dan dihapus: '%s'\n", bagian, namaInput);
        bagian++;
    }

    fclose(fpOut);

    if (ditemukan) {
        printf("Selesai! Semua bagian digabung menjadi '%s'.\n", namaFileOutput);
    } else {
        printf("Error: Tidak ada file bagian yang ditemukan.\n");
        remove(namaFileOutput);
    }
}

int main() {
    int pilihan, opsiSatuan;
    char namaFile[256];
    long ukuranInput, ukuranBytes;

    while (1) {
        printf("1. Enkripsi file (namefile.typefile)\n");
        printf("2. Dekripsi file (namefile.typefile)\n");
        printf("3. Bagi file (Byte/Mega)\n");
        printf("4. Gabung file\n");
        printf("0. Keluar\n");
        printf("Pilihan: ");
        scanf("%d", &pilihan);

        switch (pilihan) {
            case 1:
                printf("Nama file: ");
                scanf("%255s", namaFile);
                enkripsiFile(namaFile);
                break;

            case 2:
                printf("Nama file: ");
                scanf("%255s", namaFile);
                dekripsiFile(namaFile);
                break;

            case 3:
                printf("Nama file: ");
                scanf("%255s", namaFile);
                printf("Pilih Satuan Ukuran:\n1. Byte\n2. Megabyte (MB)\nPilihan [1/2]: ");
                scanf("%d", &opsiSatuan);
                printf("Masukkan besar ukuran: ");
                scanf("%ld", &ukuranInput);
                
                if (opsiSatuan == 2) {
                    ukuranBytes = ukuranInput * 1024 * 1024;
                } else {
                    ukuranBytes = ukuranInput;
                }
                
                bagiFile(namaFile, ukuranBytes);
                break;

            case 4:
                printf("Nama file output asli (cth: dataMahasiswa.txt): ");
                scanf("%255s", namaFile);
                gabungFile(namaFile);
                break;

            case 0:
                printf("Keluar dari program.\n");
                return 0;

            default:
                printf("Pilihan tidak valid.\n");
        }
    }
    return 0;
}