#include "./functional/functional.c"

// struct ITEM {
//     char name[255];
//     int price;
//     enum TYPE type;
//     int weight;
//     bool is_big_volume;
//     int qty;
// };

int main() {
    struct ITEM my_item = {"Fuad", 1000, PILIHAN_PELANGGAN, 500, true, 1};
    struct ITEM my_item2 = {"Fuad", 1000, PILIHAN_PELANGGAN, 1999, false, 1};
    struct ITEM my_item3 = {"Fuad", 1000, PILIHAN_PELANGGAN, 5000, true, 1};
    // struct ITEM my_item4 = {"Fuad", 1000, PILIHAN_PELANGGAN, 500, true, 1};
    // struct ITEM my_item5 = {"Fuad", 1000, PILIHAN_PELANGGAN, 500, true, 1};
    // struct ITEM my_item6 = {"Fuad", 1000, PILIHAN_PELANGGAN, 500, true, 1};
    // struct ITEM my_item7 = {"Fuad", 1000, PILIHAN_PELANGGAN, 500, true, 1};

    int item_count = sizeof(items) / sizeof(items[0]);

    for (int i = 0; i < item_count; i++) {
        print_item_summary(items[i]);
    }


}