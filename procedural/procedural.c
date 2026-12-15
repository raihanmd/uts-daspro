#include "../bill.h"
#include "../const.h"
#include "../data.h"

void calc_bill(const struct CART *cart, struct BILL *out) {
  out->price = 0;
  out->fee = 0;
  out->weight = 0;

  for (int i = 0; i < cart->count; i++) {
    const struct ITEM *item = &items[cart->lines[i].item_index];
    int qty = cart->lines[i].qty;

    out->price += (long)item->price * qty;

    int percent =
        item->type == BUYER_PICK ? FEE_BUYER_PERCENT : FEE_SELLER_PERCENT;
    out->fee += (long)item->price * qty * percent / PERCENT_DENOM;

    int weight = item->is_big_volume ? item->weight * 2 : item->weight;
    out->weight += (long)weight * qty;
  }

  long billable =
      out->weight < MIN_BILLABLE_GRAM ? MIN_BILLABLE_GRAM : out->weight;
  out->baggage = billable * TARIF_BAGGAGE_PER_KG / GRAM_PER_KG;

  out->total_yen = out->price + out->fee + out->baggage;
  out->total_rp = out->total_yen * KURS_YEN;

  if (out->total_rp <= DISCOUNT_THRESHOLD_RP) {
    out->discount = 0;
  } else {
    out->discount = out->total_rp * DISCOUNT_PERCENT / PERCENT_DENOM;
  }

  out->pay = out->total_rp - out->discount;
}
