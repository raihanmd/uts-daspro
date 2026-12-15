#include "bill.h"
#include "cli.h"
#include <stdio.h>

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