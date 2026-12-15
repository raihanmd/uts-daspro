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

void calc_bill_functional(const struct CART *cart, struct BILL *out);

void calc_bill_procedural(const struct CART *cart, struct BILL *out);

void print_bill(const struct BILL *bill);

#endif