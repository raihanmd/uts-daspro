#include <stdbool.h>

#ifndef DATA
#define DATA

enum TYPE {
  BUYER_PICK,
  SELLER_PICK,
};

// * NOTE: int is 4 bytes long
struct ITEM {
  char name[50];
  enum TYPE type;
  bool is_big_volume;
  int price;
  int weight;
  int qty;
};

#endif
