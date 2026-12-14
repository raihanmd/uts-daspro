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

    int item_count = 

    int baggage_weight = calc_baggage_weight(my_item);
    printf("%d\n", calc_baggage_tariff(baggage_weight));
    printf("%d\n", calc_baggage_tariff(calc_baggage_weight(my_item2)));
    printf("%d\n", calc_baggage_tariff(calc_baggage_weight(my_item3)));

    int total_yen = my_item.price * my_item.qty;
    int total_idr = calc_kurs_idr(total_yen);
    
    printf("%s: Rp %d\n", my_item.name, total_idr);
}