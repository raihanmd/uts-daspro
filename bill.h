#ifndef BILL_H
#define BILL_H

#include "data.h"

struct BILL {
  long price;
  long fee;
  long weight;
  long baggage;
  long total_yen;
  long total_rp;
  long discount;
  long pay;
};

void calc_bill(const struct CART *cart, struct BILL *out);

void print_bill(const struct BILL *bill);

#endif