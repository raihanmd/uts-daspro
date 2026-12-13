#include <stdio.h>

// Konstanta aturan bisnis TERJASTIP
const double KURS_YEN = 110.0;
const double FEE_PELANGGAN = 0.20;
const double FEE_SELLER = 0.30;
const double TARIF_BAGASI = 1300.0;
const double BATAS_DISKON = 1000000.0;
const double PERSEN_DISKON = 0.05;

// fungsi-fungsi buat ngitung harga, fee, berat, sama diskon

// hitung harga barang dikali jumlah beli
double hitung_sub_harga(double harga, int qty) { return harga * qty; }

// hitung fee jastip: tipe 1 = pelanggan (20%), selain itu seller (30%)
double hitung_sub_fee(double sub_harga, int tipe) {
  if (tipe == 1) {
    return sub_harga * FEE_PELANGGAN;
  } else {
    return sub_harga * FEE_SELLER;
  }
}

// hitung berat total barang, kalau bulky beratnya dikali 2
double hitung_sub_berat(double berat, int qty, int bulky) {
  if (bulky == 1) {
    return berat * qty * 2.0;
  } else {
    return berat * qty;
  }
}

// Rekursi untuk menjumlahkan harga semua barang di keranjang
double jumlah_harga_rekursif(double harga[], int qty[], int n) {
  if (n == 0)
    return 0;
  return hitung_sub_harga(harga[n - 1], qty[n - 1]) +
         jumlah_harga_rekursif(harga, qty, n - 1);
}

// Rekursi untuk menjumlahkan fee jastip semua barang di keranjang
double jumlah_fee_rekursif(double harga[], int qty[], int tipe[], int n) {
  if (n == 0)
    return 0;
  double sub = hitung_sub_harga(harga[n - 1], qty[n - 1]);
  return hitung_sub_fee(sub, tipe[n - 1]) +
         jumlah_fee_rekursif(harga, qty, tipe, n - 1);
}

// Rekursi untuk menjumlahkan berat semua barang di keranjang
double jumlah_berat_rekursif(double berat[], int qty[], int bulky[], int n) {
  if (n == 0)
    return 0;
  return hitung_sub_berat(berat[n - 1], qty[n - 1], bulky[n - 1]) +
         jumlah_berat_rekursif(berat, qty, bulky, n - 1);
}

// ubah gram ke kg, minimal ditagih 1000 gram (1 kg)
double hitung_berat_kg(double total_gram) {
  double berat_tagih = total_gram;
  if (berat_tagih < 1000.0) {
    berat_tagih = 1000.0;
  }
  return berat_tagih / 1000.0;
}

// hitung biaya bagasi berdasarkan berat kg
double hitung_bagasi(double total_gram) {
  return hitung_berat_kg(total_gram) * TARIF_BAGASI;
}

// ubah total yen ke rupiah
double ke_rupiah(double total_yen) { return total_yen * KURS_YEN; }

// kasih diskon 5% kalau total belanja lebih dari 1 juta
double hitung_diskon(double total_rp) {
  if (total_rp > BATAS_DISKON) {
    return total_rp * PERSEN_DISKON;
  } else {
    return 0;
  }
}

// total bayar setelah dikurangi diskon
double hitung_total_akhir(double total_rp) {
  return total_rp - hitung_diskon(total_rp);
}

// fungsi buat nampilin angka jadi format rupiah (misal Rp 1.000.000,00)
void tampil_rupiah(double uang) {
  long bulat = (long)uang;
  int koma = (int)((uang - bulat) * 100 + 0.5);
  if (koma >= 100) {
    bulat = bulat + 1;
    koma = koma - 100;
  }

  if (bulat >= 1000000) {
    long juta = bulat / 1000000;
    long ribu = (bulat % 1000000) / 1000;
    long sisa = bulat % 1000;
    printf("Rp %ld.%03ld.%03ld,%02d", juta, ribu, sisa, koma);
  } else if (bulat >= 1000) {
    long ribu = bulat / 1000;
    long sisa = bulat % 1000;
    printf("Rp %ld.%03ld,%02d", ribu, sisa, koma);
  } else {
    printf("Rp %ld,%02d", bulat, koma);
  }
}

// cetak rincian belanja dan struk pembayaran
void cetak_struk(char nama[][40], double harga[], double berat[], int qty[],
                 int tipe[], int bulky[], int n) {
  printf("\n--- RINCIAN BELANJA ---\n");
  for (int i = 0; i < n; i++) {
    double sh = hitung_sub_harga(harga[i], qty[i]);
    double sf = hitung_sub_fee(sh, tipe[i]);
    double sb = hitung_sub_berat(berat[i], qty[i], bulky[i]);
    printf("%d. %s (x%d) = %.0f Yen | Fee: %.1f Yen | Berat: %.0f g\n", i + 1,
           nama[i], qty[i], sh, sf, sb);
  }

  // Panggil fungsi-fungsi murni secara berantai
  double total_harga_yen = jumlah_harga_rekursif(harga, qty, n);
  double total_fee_yen = jumlah_fee_rekursif(harga, qty, tipe, n);
  double total_berat_g = jumlah_berat_rekursif(berat, qty, bulky, n);
  double berat_kg = hitung_berat_kg(total_berat_g);
  double biaya_bagasi = hitung_bagasi(total_berat_g);
  double total_yen = total_harga_yen + total_fee_yen + biaya_bagasi;
  double total_rp = ke_rupiah(total_yen);
  double diskon_rp = hitung_diskon(total_rp);
  double bayar_akhir = hitung_total_akhir(total_rp);

  printf("\n================ STRUK PEMBAYARAN ================\n");
  printf("Total Harga Barang : %.2f Yen\n", total_harga_yen);
  printf("Total Fee Jastip   : %.2f Yen\n", total_fee_yen);
  printf("Total Berat        : %.0f gram (Ditagih: %.2f kg)\n", total_berat_g,
         berat_kg);
  printf("Biaya Bagasi       : %.2f Yen\n", biaya_bagasi);
  printf("--------------------------------------------------\n");
  printf("Subtotal (Yen)     : %.2f Yen\n", total_yen);
  printf("Subtotal (Rupiah)  : ");
  tampil_rupiah(total_rp);
  printf("\n");
  printf("Diskon 5%%          : ");
  tampil_rupiah(diskon_rp);
  printf("\n");
  printf("TOTAL BAYAR AKHIR  : ");
  tampil_rupiah(bayar_akhir);
  printf("\n");
  printf("==================================================\n");
}

int main() {
  char nama_katalog[8][40] = {"HEAD Junior Tennis Racket",
                              "On Cloudsurfer 2 Running Shoes",
                              "Sweat Pull Parka",
                              "Bourbon Alfort Mini Chocolate",
                              "Legato Largo Pass Case",
                              "Noir Deli Sealed Container",
                              "Biore UV Aquarich Watery Cream",
                              "Tsujiri Matcha Milk"};
  double harga_katalog[8] = {4980, 20900, 2990, 699, 3190, 110, 1209, 1018};
  double berat_katalog[8] = {325, 600, 280, 80, 450, 100, 50, 190};
  int tipe_katalog[8] = {1, 1, 1, 1, 1, 2, 2, 2};
  int bulky_katalog[8] = {1, 1, 0, 0, 0, 0, 0, 0};

  char keranjang_nama[30][40];
  double keranjang_harga[30];
  double keranjang_berat[30];
  int keranjang_qty[30];
  int keranjang_tipe[30];
  int keranjang_bulky[30];
  int jumlah_item = 0;

  int pilih_menu;

  while (1) {
    printf("\n================================================================="
           "====\n");
    printf("              APLIKASI JASTIP JEPANG - TERJASTIP (FUNGSIONAL)      "
           "  \n");
    printf("==================================================================="
           "==\n");
    printf("No | Nama Barang                     | Harga(Yen) | Berat(g) | "
           "Tipe\n");
    printf("-------------------------------------------------------------------"
           "--\n");
    for (int i = 0; i < 8; i++) {
      printf("%d  | %-31s | %10.0f | %8.0f | ", i + 1, nama_katalog[i],
             harga_katalog[i], berat_katalog[i]);
      if (tipe_katalog[i] == 1) {
        printf("Pelanggan 20%%");
      } else {
        printf("Seller 30%%");
      }
      if (bulky_katalog[i] == 1) {
        printf(" (Bulky)");
      }
      printf("\n");
    }
    printf("==================================================================="
           "==\n");
    printf("Isi keranjang: %d barang\n", jumlah_item);
    printf("1. Pilih dari katalog\n");
    printf("2. Input barang manual\n");
    printf("3. Kosongkan keranjang\n");
    printf("4. Checkout & hitung total\n");
    printf("5. Muat preset skenario (1 / 2 / 3)\n");
    printf("0. Keluar\n");
    printf("Masukkan pilihan (0-5): ");

    if (scanf("%d", &pilih_menu) != 1 || pilih_menu < 0 || pilih_menu > 5) {
      printf("Input salah! Harus angka 0 sampai 5.\n");
      while (getchar() != '\n')
        ;
      continue;
    }

    if (pilih_menu == 0) {
      printf("Terima kasih.\n");
      break;
    } else if (pilih_menu == 1) {
      int no_barang, qty;
      printf("Pilih nomor barang (1-8): ");
      if (scanf("%d", &no_barang) != 1 || no_barang < 1 || no_barang > 8) {
        printf("Nomor barang tidak ada!\n");
        while (getchar() != '\n')
          ;
        continue;
      }
      printf("Jumlah beli: ");
      if (scanf("%d", &qty) != 1 || qty <= 0) {
        printf("Jumlah harus lebih dari 0!\n");
        while (getchar() != '\n')
          ;
        continue;
      }

      int idx = no_barang - 1;
      int k = 0;
      while (nama_katalog[idx][k] != '\0') {
        keranjang_nama[jumlah_item][k] = nama_katalog[idx][k];
        k++;
      }
      keranjang_nama[jumlah_item][k] = '\0';

      keranjang_harga[jumlah_item] = harga_katalog[idx];
      keranjang_berat[jumlah_item] = berat_katalog[idx];
      keranjang_qty[jumlah_item] = qty;
      keranjang_tipe[jumlah_item] = tipe_katalog[idx];
      keranjang_bulky[jumlah_item] = bulky_katalog[idx];
      jumlah_item++;

      printf("Barang berhasil masuk keranjang.\n");

    } else if (pilih_menu == 2) {
      double h_baru, b_baru;
      int q_baru, t_baru, blk_baru;

      printf("Nama barang: ");
      scanf(" %39[^\n]", keranjang_nama[jumlah_item]);

      printf("Harga satuan (Yen): ");
      if (scanf("%lf", &h_baru) != 1 || h_baru <= 0) {
        printf("Harga tidak valid!\n");
        while (getchar() != '\n')
          ;
        continue;
      }
      printf("Berat satuan (gram): ");
      if (scanf("%lf", &b_baru) != 1 || b_baru <= 0) {
        printf("Berat tidak valid!\n");
        while (getchar() != '\n')
          ;
        continue;
      }
      printf("Jumlah beli: ");
      if (scanf("%d", &q_baru) != 1 || q_baru <= 0) {
        printf("Jumlah tidak valid!\n");
        while (getchar() != '\n')
          ;
        continue;
      }
      printf("Tipe pilihan (1 = Pelanggan 20%%, 2 = Seller 30%%): ");
      if (scanf("%d", &t_baru) != 1 || (t_baru != 1 && t_baru != 2)) {
        printf("Tipe harus 1 atau 2!\n");
        while (getchar() != '\n')
          ;
        continue;
      }
      printf("Barang bervolume besar? (1 = Ya, 0 = Tidak): ");
      if (scanf("%d", &blk_baru) != 1 || (blk_baru != 0 && blk_baru != 1)) {
        printf("Pilihan harus 1 atau 0!\n");
        while (getchar() != '\n')
          ;
        continue;
      }

      keranjang_harga[jumlah_item] = h_baru;
      keranjang_berat[jumlah_item] = b_baru;
      keranjang_qty[jumlah_item] = q_baru;
      keranjang_tipe[jumlah_item] = t_baru;
      keranjang_bulky[jumlah_item] = blk_baru;
      jumlah_item++;

      printf("Barang manual berhasil ditambahkan.\n");

    } else if (pilih_menu == 3) {
      jumlah_item = 0;
      printf("Keranjang sudah dikosongkan.\n");

    } else if (pilih_menu == 4) {
      if (jumlah_item == 0) {
        printf("Keranjang masih kosong, pilih barang dulu!\n");
        continue;
      }
      cetak_struk(keranjang_nama, keranjang_harga, keranjang_berat,
                  keranjang_qty, keranjang_tipe, keranjang_bulky, jumlah_item);

    } else if (pilih_menu == 5) {
      int scen;
      printf("Pilih skenario (1, 2, atau 3): ");
      if (scanf("%d", &scen) != 1 || scen < 1 || scen > 3) {
        printf("Pilihan skenario harus 1, 2, atau 3!\n");
        while (getchar() != '\n')
          ;
        continue;
      }

      jumlah_item = 0;
      int list_idx[3], list_qty[3], banyak = 0;

      if (scen == 1) {
        list_idx[0] = 0;
        list_qty[0] = 1;
        list_idx[1] = 1;
        list_qty[1] = 1;
        list_idx[2] = 2;
        list_qty[2] = 1;
        banyak = 3;
      } else if (scen == 2) {
        list_idx[0] = 3;
        list_qty[0] = 12;
        list_idx[1] = 4;
        list_qty[1] = 1;
        list_idx[2] = 5;
        list_qty[2] = 1;
        banyak = 3;
      } else {
        list_idx[0] = 6;
        list_qty[0] = 2;
        list_idx[1] = 7;
        list_qty[1] = 3;
        banyak = 2;
      }

      for (int i = 0; i < banyak; i++) {
        int idx = list_idx[i];
        int k = 0;
        while (nama_katalog[idx][k] != '\0') {
          keranjang_nama[jumlah_item][k] = nama_katalog[idx][k];
          k++;
        }
        keranjang_nama[jumlah_item][k] = '\0';

        keranjang_harga[jumlah_item] = harga_katalog[idx];
        keranjang_berat[jumlah_item] = berat_katalog[idx];
        keranjang_qty[jumlah_item] = list_qty[i];
        keranjang_tipe[jumlah_item] = tipe_katalog[idx];
        keranjang_bulky[jumlah_item] = bulky_katalog[idx];
        jumlah_item++;
      }

      printf(
          "Preset Skenario %d berhasil dimuat! Pilih menu 4 untuk checkout.\n",
          scen);
    }
  }

  return 0;
}

/*
Convert yen to rupiah with fixed rate defined above (1 円 - 110 IDR)

@param[in] yen_amount The amount of yen
@param[out] rupiah amount in specified yen amount
*/
int calc_kurs_idr(int yen_amount) { return yen_amount * KURS_YEN; }

/*
Calculate baggage tariff with provided weight in yen

@param[in] weight Weight input
@param[out] yen output
*/
int calc_baggage_tariff(int weight) {
  // prevent kalau weight < 1 hasilnya 1
  int final_weight = min_weight(weight);
  return (final_weight / 1000) * BAGGAGE_TARIFF;
}

void print_item_summary(struct ITEM item) {
  int baggage_weight = calc_baggage_weight(item);
  int total_idr = calc_kurs_idr(item.price * item.qty);
  int baggage_cost = calc_baggage_tariff(baggage_weight);

  printf("%s: Harga Rp %d, Tarif bagasi Rp %d\n", item.name, total_idr,
         baggage_cost);
}

/*
Hitung minimal bagasi
- Input: (number)
- Process: number kurang dari 0 ? return 1 : return number
- Output: weight
*/

/*
Hitung minimal bagasi
- Input: (number)
- Process: number kurang dari 0 ? return 1 : return number
- Output: weight
*/
