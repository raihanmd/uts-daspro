#ifndef DATA_H
#define DATA_H

#include <stdbool.h>

#define NAME_MAX 50

enum TYPE {
  BUYER_PICK,
  SELLER_PICK,
};

// * NOTE: int is 4 bytes long
struct ITEM {
  char name[NAME_MAX];
  enum TYPE type;
  bool is_big_volume;
  int price;  // Yen
  int weight; // gram
};

// jumlah barang di katalog, dihitung dari array items[] di data.c
extern const int item_count;

extern struct ITEM items[];

// label tipe jastip buat ditampilin di katalog
const char *type_label(enum TYPE type);

#endif
