#include "../bill.h"
#include "../const.h"
#include "../data.h"

/*
Calc price with procedural approach, store in bill pointer out

@param[in] item The item
@param[in] qty The qty
@param[in] *out bill ptr
*/
static void proc_price(const struct ITEM *item, int qty, struct BILL *out) {
  out->price += (long)item->price * qty;
}

/*
Fee calculation, store result in out ptr

@param[in] item The item
@param[in] qty Quantity
@param[in] *out bill ptr
*/
static void proc_fee(const struct ITEM *item, int qty, struct BILL *out) {
  int percent =
      item->type == BUYER_PICK ? FEE_BUYER_PERCENT : FEE_SELLER_PERCENT;
  out->fee += (long)item->price * qty * percent / PERCENT_DENOM;
}

/*
Calc weight to bill struct ptr

@param[in] item The item
@param[in] qty Quantity
@param[in] *out bill ptr
*/
static void proc_weight(const struct ITEM *item, int qty, struct BILL *out) {
  int weight = item->is_big_volume ? item->weight * 2 : item->weight;
  out->weight += (long)weight * qty;
}

/*
Calc billable weight

@param[in] *out bill ptr
*/

static void proc_baggage(struct BILL *out) {
  long billable =
      out->weight < MIN_BILLABLE_GRAM ? MIN_BILLABLE_GRAM : out->weight;
  out->baggage = billable * TARIF_BAGGAGE_PER_KG / GRAM_PER_KG;
}

/*
Calc total yen, total price + fee + baggage fee

@param[in] *out bill ptr
*/
static void proc_total_yen(struct BILL *out) {
  out->total_yen = out->price + out->fee + out->baggage;
}

/*
Calc yen to rp rate, sotred to bill struct ptr

@param[in] *out bill ptr
*/
static void proc_total_rp(struct BILL *out) {
  out->total_rp = out->total_yen * KURS_YEN;
}

/*
Calc discount if threshold hit

@param[in] *out bill ptr
*/
static void proc_discount(struct BILL *out) {
  if (out->total_rp <= DISCOUNT_THRESHOLD_RP) {
    out->discount = 0;
    return;
  }
  out->discount = out->total_rp * DISCOUNT_PERCENT / PERCENT_DENOM;
}

/*
Calc final pay bill

@param[in] *out bill ptr
*/
static void proc_pay(struct BILL *out) {
  out->pay = out->total_rp - out->discount;
}

void calc_bill(const struct CART *cart, struct BILL *out) {
  out->price = 0;
  out->fee = 0;
  out->weight = 0;

  for (int i = 0; i < cart->count; i++) {
    const struct ITEM *item = &items[cart->lines[i].item_index];
    int qty = cart->lines[i].qty;

    proc_price(item, qty, out);
    proc_fee(item, qty, out);
    proc_weight(item, qty, out);
  }

  proc_baggage(out);
  proc_total_yen(out);
  proc_total_rp(out);
  proc_discount(out);
  proc_pay(out);
}
