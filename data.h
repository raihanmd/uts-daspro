#include <stdbool.h>

#ifndef DATA
#define DATA

enum TYPE {
  PILIHAN_PELANGGAN,
  PILIHAN_SELLER,
};

struct ITEM {
  char name[50];
  enum TYPE type;
  bool is_big_volume;
  int price;
  int weight;
  int qty;
};

#endif
