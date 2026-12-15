#include "bill.h"
#include <stdio.h>

/*
Print an amount with dot as thousand separator (3903493 -> 3.903.493)

@param[in] value Amount to print
@param[out] number printed to stdout
*/
static void print_thousand(long value) {
  char digits[24];
  unsigned long mag = value < 0 ? -(unsigned long)value : (unsigned long)value;
  int len = snprintf(digits, sizeof digits, "%lu", mag);

  if (value < 0)
    putchar('-');

  for (int i = 0; i < len; i++) {
    if (i > 0 && (len - i) % 3 == 0)
      putchar('.');
    putchar(digits[i]);
  }
}

/*
Print the whole bill as a receipt

@param[in] bill Bill to print
@param[out] receipt printed to stdout
*/
void print_bill(const struct BILL *bill) {
  printf("\n================ STRUK TERJASTIP ================\n");

  printf("Harga barang    : ");
  print_thousand(bill->price);
  printf(" 円\n");

  printf("Fee jastip      : ");
  print_thousand(bill->fee);
  printf(" 円\n");

  printf("Berat           : ");
  print_thousand(bill->weight);
  printf(" g\n");

  printf("Biaya bagasi    : ");
  print_thousand(bill->baggage);
  printf(" 円\n");

  printf("-----------------------------------------------\n");

  printf("Total           : ");
  print_thousand(bill->total_yen);
  printf(" 円\n");

  printf("Total rupiah    : Rp ");
  print_thousand(bill->total_rp);
  printf("\n");

  printf("Diskon          : Rp ");
  print_thousand(bill->discount);
  printf("\n");

  printf("-----------------------------------------------\n");

  printf("BAYAR           : Rp ");
  print_thousand(bill->pay);
  printf("\n");
}