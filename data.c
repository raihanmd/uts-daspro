#include "data.h"
#include <stdbool.h>
#include <stddef.h>

/**
Skenario 1
- barang 1 Sweater
    2_990 円
    Pilihan pelanggan
    325g
    qty 1
- barang 2 Sepatu
    20_900 円
    Pilihan pelanggan
    600g
    qty 1 pasang
- barang 3 Raket
    4_980 円
    Pilihan pelanggan
    280g
    qty 1
*/

struct ITEM items[] = {
    {"Sweater", BUYER_PICK, false, 2990, 325},
    {"Sepatu", BUYER_PICK, true, 20900, 600},
    {"Raket", BUYER_PICK, true, 4980, 280},
    {"Coklat", BUYER_PICK, false, 149, 80},
    {"Tas", BUYER_PICK, false, 3190, 450},
    {"Food Box", SELLER_PICK, false, 100, 100},
    {"Sunscreen", SELLER_PICK, false, 1209, 50},
    {"Matcha", SELLER_PICK, false, 1018, 190},
};

const int item_count = (int)(sizeof(items) / sizeof(items[0]));

const char *type_label(enum TYPE type) {
  return (type == BUYER_PICK) ? "Pelanggan 20%" : "Seller 30%";
}
