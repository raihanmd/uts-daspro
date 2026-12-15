#include "cli.h"
#include "bill.h"
#include "const.h"
#include "data.h"
#include <stdio.h>

// const width, len table
#define NO_COL 2
#define NAME_COL 14
#define PRICE_COL 11
#define WEIGHT_COL 9
#define TYPE_COL 13
#define VOLUME_COL 10

/*
Print an amount with dot as thousand separator (3903493 -> 3.903.493)

@param[in] value Amount to print
@param[out] number printed to stdout
*/
void print_thousand(long value) {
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

static void print_dashes(int width) {
  for (int i = 0; i < width; i++)
    putchar('-');
  putchar('\n');
}

/*
Wait until the user presses a key so the next output is not printed on top of
the current screen

@param[in] none
@param[out] nothing, returns after a newline is read or stdin ends
*/
static void wait_any_key(void) {
  int c;

  printf("\nTekan tombol apa saja untuk lanjutkan...");
  fflush(stdout);

  // read_int already emptied the previous line, so the first getchar waits for
  // the next key press; stop when the line ends or stdin is exhausted
  while ((c = getchar()) != '\n' && c != EOF) {
  }
}

/*
Print the whole catalog inside items[] as a table

@param[in] none
@param[out] table printed to stdout
*/
void print_catalog(void) {
  printf("\n%*s | %-*s | %*s | %*s | %-*s | %-*s\n", NO_COL, "No", NAME_COL,
         "Nama Barang", PRICE_COL, "Harga (Yen)", WEIGHT_COL, "Berat (g)",
         TYPE_COL, "Tipe", VOLUME_COL, "Volume");
  print_dashes(NO_COL + 3 + NAME_COL + 3 + PRICE_COL + 3 + WEIGHT_COL + 3 +
               TYPE_COL + 3 + VOLUME_COL);

  for (int i = 0; i < item_count; i++) {
    long price = items[i].price;
    int price_len = snprintf(NULL, 0, "%ld", price);
    int price_width = price_len + (price_len - 1) / 3;

    printf("%*d | %-*s | %*s", NO_COL, i + 1, NAME_COL, items[i].name,
           PRICE_COL - price_width - 2, "");
    print_thousand(price);
    printf(" 円 | %*d g | %-*s | %s\n", WEIGHT_COL - 2, items[i].weight, TYPE_COL,
           type_label(items[i].type),
           items[i].is_big_volume ? "besar (x2)" : "normal");
  }
  print_dashes(NO_COL + 3 + NAME_COL + 3 + PRICE_COL + 3 + WEIGHT_COL + 3 +
               TYPE_COL + 3 + VOLUME_COL);
}

/*
Read an integer from stdin inside min..max, keep asking again with an error
message until the input is valid, then flush the rest of the line so bad input
(letters, extra chars) never loops forever

Result is assigned to pointer *out only when the input is valid

@param[in] prompt Text printed before reading
@param[in] min Lowest accepted value
@param[in] max Highest accepted value
@param[out] false only when stdin is exhausted (EOF), otherwise true
*/
bool read_int(const char *prompt, int min, int max, int *out) {
  int value;
  int c;

  for (;;) {
    printf("%s", prompt);

    // 1 -> success
    // 0 -> fail
    // -1 -> EOF
    if (scanf("%d", &value) != 1)
      // invalid -> force outt of range so will be invalid also later
      value = min - 1;

    // C need handling clear buffer, if user
    // e.g input 123abc, scanf() will only get 123, abc will remain in buffer
    // this line is to clear that stuff
    while ((c = getchar()) != '\n' && c != EOF) {
    }

    // guard for make sure user can only input the valid range otherwise ask
    // again
    if (value < min || value > max) {
      if (feof(stdin))
        return false;

      printf("Input salah! Masukkan angka %d sampai %d.\n", min, max);
      continue;
    }

    *out = value;
    return true;
  }
}

/*
Add qty of an item into the cart, same item already inside means its qty is
added instead of creating a new line, rejected when the final qty would pass
QTY_MAX_PER_LINE

@param[in] cart Cart to fill
@param[in] item_index Index into items[]
@param[in] qty Quantity of items intended to buy
@param[out] true when the cart is updated
*/
bool add_line(struct CART *cart, int item_index, int qty) {
  if (item_index < 0 || item_index >= item_count)
    return false;
  if (qty <= 0 || qty > QTY_MAX_PER_LINE)
    return false;

  for (int i = 0; i < cart->count; i++) {
    // append qty to existing cart
    if (cart->lines[i].item_index == item_index) {
      // forbid append that exceed the max qty per item
      if (cart->lines[i].qty > QTY_MAX_PER_LINE - qty)
        return false;
      cart->lines[i].qty += qty;
      return true;
    }
  }

  // if not add qty, we add new item
  cart->lines[cart->count].item_index = item_index;
  cart->lines[cart->count].qty = qty;
  cart->count++;
  return true;
}

/*
Return qty of one item already inside the cart

@param[in] cart Cart to search
@param[in] item_index Index into items[]
@param[out] qty of the item, 0 when the item is not in the cart
*/
int cart_qty_of(const struct CART *cart, int item_index) {
  for (int i = 0; i < cart->count; i++)
    if (cart->lines[i].item_index == item_index)
      return cart->lines[i].qty;
  return 0;
}

/*
Check whether the cart has no item at all

@param[in] cart Cart to check
@param[out] true when nothing has been added
*/
bool cart_is_empty(const struct CART *cart) { return cart->count == 0; }

/*
Print the cart content as a simple list of catalog number and qty

@param[in] cart Cart to show
@param[out] list printed to stdout
*/
void print_cart(const struct CART *cart) {
  if (cart_is_empty(cart)) {
    printf("\nKeranjang masih kosong.\n");
    return;
  }

  printf("\nIsi keranjang:\n");
  for (int i = 0; i < cart->count; i++)
    printf("  %d.  %s x %d\n", i + 1, items[cart->lines[i].item_index].name,
           cart->lines[i].qty);
}

/*
Print the main menu
*/
void print_menu(void) {
  printf("\n================ TERJASTIP ================\n");
  printf("1. Pilih barang dari katalog\n");
  printf("2. Kosongkan keranjang\n");
  printf("3. Pilih preset skenario\n");
  printf("4. Checkout\n");
  printf("0. Keluar\n");
}

/*
Main Loop
*/
void main_loop() {
  struct CART cart = {};

  for (;;) {
    int input_menu = -1;

    print_catalog();
    print_cart(&cart);
    print_menu();

    // read_int already re-asks on wrong input; false means stdin is exhausted,
    // so leaving now is the only way to avoid printing the menu forever
    if (!read_int("Pilihan: ", 0, 4, &input_menu))
      return;
    printf("\n");

    switch (input_menu) {
    case 0:
      printf("Bye!");
      return;
    case 1: {
      int item_no;
      int qty;
      int remaining;
      char qty_prompt[64];

      // read_int re-asks on wrong input, so false means stdin is exhausted
      if (!read_int("Masukan pilihan barang: ", 1, item_count, &item_no))
        return;

      remaining = QTY_MAX_PER_LINE - cart_qty_of(&cart, item_no - 1);
      if (remaining == 0) {
        printf("Barang ini sudah mencapai batas %d.\n", QTY_MAX_PER_LINE);
        break;
      }

      snprintf(qty_prompt, sizeof qty_prompt,
               "Masukan jumlah (max %d): ", remaining);
      if (!read_int(qty_prompt, 1, remaining, &qty))
        return;

      // catalog shows 1..item_count, cart stores 0-based index
      if (!add_line(&cart, item_no - 1, qty))
        printf("Gagal menambah barang.\n");

      print_cart(&cart);
      break;
    }
    case 2:
      cart = (struct CART){0};
      printf("Keranjang sudah dikosongkan.\n");
      break;
    case 3: {
      int preset;

      if (!read_int("Pilih preset skenario (1-3): ", 1, 3, &preset))
        return;

      // preset will reset the cart
      cart = (struct CART){0};

      if (preset == 1) {
        add_line(&cart, 0, 1);
        add_line(&cart, 1, 1);
        add_line(&cart, 2, 1);
      } else if (preset == 2) {
        add_line(&cart, 3, 12);
        add_line(&cart, 4, 1);
        add_line(&cart, 5, 1);
      } else {
        add_line(&cart, 6, 2);
        add_line(&cart, 7, 3);
      }

      printf("Preset Skenario %d berhasil dimuat!\n", preset);
      print_cart(&cart);
      break;
    }
    case 4: {
      struct BILL bill;

      if (cart_is_empty(&cart)) {
        printf("Keranjang masih kosong, tidak ada yang bisa dicheckout.\n");
        break;
      }

      calc_bill(&cart, &bill);
      print_bill(&bill);

      cart = (struct CART){0};
      printf("\nKeranjang sudah dikosongkan.\n");
      break;
    }
    }

    wait_any_key();
  }
}
