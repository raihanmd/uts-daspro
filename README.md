# Tugas UTS Dasar Pemrograman - TERJASTIP

Repository ini berisi program kasir jastip barang dari Jepang ke Indonesia (TERJASTIP) dalam bahasa C untuk memenuhi tugas proyek UTS Dasar Pemrograman.

Program dibuat dalam dua versi untuk membandingkan pendekatan **Prosedural** dan **Fungsional**.

## Struktur Folder

- `procedural/procedural.c` : Program dengan pendekatan prosedural (proses perhitungan ditulis berurutan di dalam `main`).
- `functional/functional.c` : Program dengan pendekatan fungsional (perhitungan dipecah ke fungsi-fungsi terpisah dan memakai rekursi untuk menghitung isi keranjang).
- `_out/` : Folder kosong untuk menyimpan hasil compile.

## Aturan Program

Sesuai ketentuan soal:

1. **Kurs Konversi**: 1 Yen = Rp 110,00.
2. **Fee Jastip**:
   - Pilihan pelanggan: 20% dari harga barang.
   - Pilihan seller: 30% dari harga barang.
3. **Biaya Bagasi**:
   - Tarif standar 1.300 Yen per kg.
   - Kalau total berat kurang dari 1.000 gram (1 kg), tetap dihitung 1 kg.
   - Barang bervolume besar (_bulky_) beratnya dikali 2.
4. **Diskon**: Potongan 5% jika total belanja setelah dikonversi ke Rupiah lebih dari Rp 1.000.000.
5. **Validasi Input**: Mengecek input supaya program tidak error atau _crash_ kalau user memasukkan angka negatif atau bukan angka.

## Fitur Menu

- **Menu 1**: Pilih barang langsung dari katalog (8 barang dari skenario 1, 2, dan 3).
- **Menu 2**: Input barang secara manual.
- **Menu 3**: Kosongkan keranjang.
- **Menu 4**: Checkout dan cetak struk pembayaran.
- **Menu 5**: Muat preset skenario 1, 2, atau 3 secara otomatis.

## Cara Compile dan Menjalankan

Pastikan sudah menginstall `gcc`, lalu jalankan perintah berikut di terminal:

**Versi Prosedural:**

```bash
gcc procedural/procedural.c -o _out/procedural.exe
./_out/procedural.exe
```

**Versi Fungsional:**

```bash
gcc functional/functional.c -o _out/functional.exe
./_out/functional.exe
```
