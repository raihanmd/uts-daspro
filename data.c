#include "data.h"
#include <stdbool.h>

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

struct ITEM items[] = {{"Sweater", PILIHAN_PELANGGAN, false, 2990, 325, 1},
                       {"Sepatu", PILIHAN_PELANGGAN, true, 20900, 600, 1},
                       {"Raket", PILIHAN_PELANGGAN, true, 4980, 280, 1}};
