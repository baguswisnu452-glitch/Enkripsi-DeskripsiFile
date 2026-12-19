# Enkripsi, Dekripsi, Bagi, dan Gabung File (C)

Program CLI berbasis bahasa C untuk melakukan enkripsi/dekripsi file sederhana menggunakan operasi **XOR** yang dilengkapi verifikasi **checksum 32-bit**, serta fitur memecah dan menggabungkan kembali file berukuran besar.

Program ini hanya menggunakan *standard library* C (`stdio.h`, `stdlib.h`, `string.h`, `stdint.h`), jadi bisa langsung di-*compile* tanpa *library* tambahan.

## Fitur Utama

* **Enkripsi File (XOR):** Mengacak isi byte file menggunakan kunci konstan `0xAB` dan menambahkan checksum 32-bit (4 byte) di akhir file.
* **Dekripsi File + Validasi Checksum:** Mengembalikan file ke bentuk semula dan memeriksa kecocokan checksum 32-bit untuk mendeteksi apakah file rusak (*corrupt*) atau sempat dimodifikasi.
* **Bagi File (Split):** Memecah satu file menjadi beberapa bagian berdasarkan ukuran dalam **Byte** atau **Megabyte (MB)** (`1 MB = 1024 × 1024 byte`).
* **Gabung File (Merge):** Menggabungkan kembali file-file bagian menjadi satu file utuh secara berurutan.

## Cara Compile dan Menjalankan

Pastikan compiler C (seperti `gcc` / MinGW) sudah terinstal.

1. **Clone repositori dan masuk ke folder proyek:**
   ```bash
   git clone [https://github.com/baguswisnu452-glitch/Enkripsi-DeskripsiFile.git](https://github.com/baguswisnu452-glitch/Enkripsi-DeskripsiFile.git)
   cd Enkripsi-DeskripsiFile
   ```

2. **Compile `main.c`:**
   ```bash
   gcc main.c -o main
   ```

3. **Jalankan program:**
   * **Windows (PowerShell / CMD):**
     ```powershell
     .\main.exe
     ```
   * **Linux / macOS:**
     ```bash
     ./main
     ```

> Letakkan file yang ingin diproses di **folder yang sama** dengan file hasil *compile* (`main.exe` / `main`) agar cukup mengetik nama filenya saja.

## Panduan Penggunaan

Saat dijalankan, program akan menampilkan menu:

```text
1. Enkripsi file (namefile.typefile)
2. Dekripsi file (namefile.typefile)
3. Bagi file (Byte/Mega)
4. Gabung file
0. Keluar
Pilihan:
```

### 1. Enkripsi File
* Pilih **`1`**, lalu masukkan nama file beserta ekstensinya (contoh: `dokumen.pdf`).
* File akan langsung diacak **menimpa file aslinya** dan ukurannya bertambah **4 byte** untuk menyimpan checksum 32-bit.
* Program menampilkan nilai checksum dalam format heksadesimal (contoh: `0x1A2B3C4D`).

### 2. Dekripsi File
* Pilih **`2`**, lalu masukkan nama file yang sebelumnya sudah dienkripsi.
* Jika checksum cocok, file akan dikembalikan ke isi aslinya dan 4 byte checksum dihapus.
* Jika file ternyata rusak, terpotong, diubah isinya, atau belum pernah dienkripsi, proses akan **dibatalkan** dan file tidak ditimpa.

### 3. Bagi File
* Pilih **`3`**, lalu masukkan nama file target (contoh: `data.txt`).
* Pilih satuan ukuran bagian:
  * **`1`** untuk Byte
  * **`2`** untuk Megabyte (MB)
* Masukkan angka ukuran tiap bagian.
* Program akan membuat file pecahan dengan format nama **`<nama> <nomor><ekstensi>`**, contohnya:
  * `data 1.txt`
  * `data 2.txt`
  * `data 3.txt`
* File asli tetap dibiarkan utuh.

### 4. Gabung File
* Pilih **`4`**, lalu masukkan **nama file asli/output** (contoh: `data.txt` — *bukan* `data 1.txt`).
* Program otomatis mencari `data 1.txt`, `data 2.txt`, dan seterusnya secara berurutan hingga tidak ada bagian berikutnya yang ditemukan.
* **Perhatian:** Setiap file pecahan akan **otomatis dihapus** setelah digabungkan ke file output.

## Catatan Penting

* **Selalu buat cadangan (*backup*):** Fitur enkripsi/dekripsi menimpa file asli secara langsung, dan fitur gabung file otomatis menghapus file-file bagian.
* **Nama file tanpa spasi:** Program membaca nama file menggunakan `scanf("%255s", ...)`, sehingga nama file input **tidak boleh mengandung spasi** (gunakan `data_mahasiswa.txt`, bukan `data mahasiswa.txt`).
* **Keamanan (edukasi):** Enkripsi XOR dengan kunci statis `0xAB` bertujuan untuk pembelajaran dan pengacakan dasar, **bukan** untuk mengamankan data sensitif di dunia nyata.
* **Hindari enkripsi ganda tanpa catatan:** Menjalankan enkripsi dua kali pada file yang sama akan menambahkan checksum dua kali, sehingga dekripsi harus dijalankan dua kali juga.
* **Penggunaan RAM & batas ukuran:** Fitur enkripsi, dekripsi, dan bagi file mengalokasikan memori (`malloc`) sesuai ukuran file atau ukuran tiap bagian. Pada Windows 64-bit, tipe data `long` maksimal sekitar **2 GB** (batas aman untuk ukuran file maupun input ukuran bagian).