#include "./functional/functional.c"

// struct ITEM {
//     char name[255];
//     int price;
//     enum TYPE type;
//     int weight;
//     bool is_big_volume;
//     int qty;
// };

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

int main() {
    struct ITEM items[] = {
        { "Sweater", 2990, PILIHAN_PELANGGAN, 325, false, 1 },
        { "Sepatu", 20900, PILIHAN_PELANGGAN, 600, true, 1 },
        { "Raket", 4980, PILIHAN_PELANGGAN, 280, true, 1 }
    };

    int item_count = sizeof(items) / sizeof(items[0]);

    for (int i = 0; i < item_count; i++) {
        print_item_summary(items[i]);
    }
}