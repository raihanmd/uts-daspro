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

// total item catalogs, impl at data.c
extern const int item_count;

extern struct ITEM items[];

// cart capacity = total item catalogs
#define CART_CAPACITY 8

struct CART_LINE {
  int item_index;
  int qty;
};

struct CART {
  struct CART_LINE lines[CART_CAPACITY];
  int count;
};

const char *type_label(enum TYPE type);

#endif
