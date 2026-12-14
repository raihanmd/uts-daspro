#include "data.h"
#include <stdio.h>

// lebar kolom tabel katalog
#define NO_COL 2
#define NAME_COL 14
#define PRICE_COL 11
#define WEIGHT_COL 9
#define TYPE_COL 13
#define VOLUME_COL 10

// 20900 -> "20.900"
static void format_yen(int yen, char *out, size_t cap) {
  char digits[16];
  int len = snprintf(digits, sizeof digits, "%d", yen);
  size_t w = 0;
  for (int i = 0; i < len && w + 2 < cap; i++) {
    if (i > 0 && (len - i) % 3 == 0)
      out[w++] = '.';
    out[w++] = digits[i];
  }
  out[w] = '\0';
}

// garis pemisah, panjangnya ngikutin lebar kolom di atas
static void print_rule(void) {
  int width = NO_COL + 3 + NAME_COL + 3 + PRICE_COL + 3 + WEIGHT_COL + 3 +
              TYPE_COL + 3 + VOLUME_COL;
  for (int i = 0; i < width; i++)
    putchar('-');
  putchar('\n');
}

void print_catalog(void) {
  printf("\n%*s | %-*s | %*s | %*s | %-*s | %-*s\n", NO_COL, "No", NAME_COL,
         "Nama Barang", PRICE_COL, "Harga (Yen)", WEIGHT_COL, "Berat (g)",
         TYPE_COL, "Tipe", VOLUME_COL, "Volume");
  print_rule();

  for (int i = 0; i < item_count; i++) {
    char price[16];
    format_yen(items[i].price, price, sizeof price);
    printf("%*d | %-*s | %*s | %*d g | %-*s | %s\n", NO_COL, i + 1, NAME_COL,
           items[i].name, PRICE_COL, price, WEIGHT_COL - 2, items[i].weight,
           TYPE_COL, type_label(items[i].type),
           items[i].is_big_volume ? "besar (x2)" : "normal");
  }
}
