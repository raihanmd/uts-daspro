# Tugas UTS Dasar Pemrograman - TERJASTIP

Repository ini berisi program kasir jastip barang dari Jepang ke Indonesia (TERJASTIP) dalam bahasa C untuk memenuhi tugas proyek UTS Dasar Pemrograman.

Program dibuat dalam dua versi untuk membandingkan pendekatan **Prosedural** dan **Fungsional**.

## Struktur Folder

```bash
#> tree
├── _out
│   ├── main.exe # compiled binary
├── functional
│   └── functional.c  # Library calculation main program dengan pendekatan functional.
├── procedural
│   └── procedural.c # Library calculation main program dengan pendekatan procedural.
├── bill.c # bill struct
├── bill.h
├── cli.c # cli handler and main loop
├── cli.h
├── const.h # const declaration
├── data.c # where data stored
├── data.h
├── main.c
├── Makefile
└── README.md
```

## Aturan Program

Sesuai ketentuan soal:

1. **Kurs Konversi**: 1 Yen = Rp 110,00.
2. **Fee Jastip**:
   - Pilihan pelanggan: 20% dari harga barang.
   - Pilihan seller: 30% dari harga barang.
3. **Biaya Bagasi**:
   - Tarif standar 1.300 Yen per kg.
   - Kalau total berat kurang dari 1.000 gram (1 kg), tetap dihitung 1 kg.
   - Barang bervolume besar beratnya dikali 2.
4. **Diskon**: Potongan 5% jika total belanja setelah dikonversi ke Rupiah lebih dari Rp 1.000.000.
5. **Validasi Input**: Mengecek input supaya program tidak error atau _crash_ kalau user memasukkan angka negatif atau bukan angka.

Catatan implementasi tambahan:

**Batas Qty** Meski tidak ada ketentuan di soal untuk maksimal quantity yang bisa dipesan, kami menetapkan aturan maksimal qty tiap barang yang dipesan adalah 1000 alasannya karena tipe data `long` di windows pakai 4 byte, berbedad dengan linux yang pakai 8 byte, untuk meminimalisir overflow diakrenakan kita pakai bahasa C, dengan berat hati kita ambil tindakan seperti itu.

## Fitur Menu

- **Menu 1**: Pilih barang langsung dari katalog.
- **Menu 2**: Kosongkan keranjang.
- **Menu 3**: Pakai preset skenario 1, 2, atau 3 secara otomatis.
- **Menu 4**: Checkout dan cetak struk pembayaran.
- **Menu 0**: Keluar.

## Cara Compile dan Menjalankan

Pastikan sudah menginstall `gcc`, ataupun `make` (optional) lalu jalankan perintah berikut di terminal:

Kalau ini muncul di terminal berarti you're good to go

```bash
#> gcc --version
gcc (GCC) 16.2.1 20260810
Copyright (C) 2026 Free Software Foundation, Inc.
This is free software; see the source for copying conditions.  There is NO
warranty; not even for MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
```

```bash
#> make --version
GNU Make 4.4.1
Built for x86_64-pc-linux-gnu
Copyright (C) 1988-2023 Free Software Foundation, Inc.
License GPLv3+: GNU GPL version 3 or later <https://gnu.org/licenses/gpl.html>
This is free software: you are free to change and redistribute it.
There is NO WARRANTY, to the extent permitted by law.
```

**Versi Prosedural:**

```bash
gcc -DUSE_PROCEDURAL ./main.c -o ./_out/main.exe && ./_out/main.exe
```

atau dengan make

```bash
make procedural
```

**Versi Fungsional:**

```bash
gcc ./main.c -o ./_out/main.exe && ./_out/main.exe
```

atau dengan make

```bash
make functional
```
