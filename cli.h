#ifndef CLI_H
#define CLI_H

#include "data.h"
#include <stdbool.h>

// read num from std in with min max range
bool read_int(const char *prompt, int min, int max, int *out);

// add item to cart, append behaviour if alr exist
bool add_line(struct CART *cart, int item_index, int qty);

// qty of one item inside the cart, 0 when not picked yet
int cart_qty_of(const struct CART *cart, int item_index);

bool cart_is_empty(const struct CART *cart);

void print_catalog(void);

void print_cart(const struct CART *cart);

void print_menu();

void print_thousand(long value);

#endif
