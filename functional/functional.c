#include "../bill.h"
#include "../const.h"
#include "../data.h"

/*
Return weight of an item, multiply by 2 (2x) if is_big_volue

@param[in] item The item
@param[out] weight in gram (mul by 2 if big volume)
*/
int calc_weight(const struct ITEM *item) {
  return item->is_big_volume ? item->weight * 2 : item->weight;
}

/*
Calc price of an item with its qty (item price x qty)

@param[in] item The item
@param[in] qty Quantity of items intended to buy
@param[out] price Yen price
*/
long calc_price(const struct ITEM *item, int qty) {
  return (long)item->price * qty;
}

/*
Calc total weight of an item with its qty, big volume already counted 2x inside
calc_weight

@param[in] item The item
@param[in] qty Quantity of items intended to buy
@param[out] weight in gram
*/
long calc_total_weight(const struct ITEM *item, int qty) {
  return (long)calc_weight(item) * qty;
}

/*
Return fee percent of a jastip type (20 for buyer pick, 30 for seller pick)

@param[in] type Jastip type
@param[out] fee in percent
*/
int fee_percent(enum TYPE type) {
  return type == BUYER_PICK ? FEE_BUYER_PERCENT : FEE_SELLER_PERCENT;
}

/*
Apply percent to an amount, rounded down (truncated) because the spec only
defines rounding for baggage weight, not for yen

@param[in] amount Amount in yen or rupiah
@param[in] percent Percent to apply
@param[out] amount after percent applied
*/
long apply_percent(long amount, int percent) {
  // 1_000 * 20%
  // 20_000 / 100
  // 200
  return amount * percent / PERCENT_DENOM;
}

/*
Calc jastip fee of an item with its qty

@param[in] item The item
@param[in] qty Quantity of items intended to buy
@param[out] fee in yen
*/
long calc_fee(const struct ITEM *item, int qty) {
  return apply_percent(calc_price(item, qty), fee_percent(item->type));
}

/*
Return billable weight, minimum 1 kg (1000 gram) even if lighter

@param[in] total_gram Total weight of the cart in gram
@param[out] billable weight in gram
*/
long calc_billable_gram(long total_gram) {
  return total_gram < MIN_BILLABLE_GRAM ? MIN_BILLABLE_GRAM : total_gram;
}

/*
Calc baggage fee fixed rate 1300 Yen per kg

@param[in] total_gram Total weight of the cart in gram
@param[out] baggage fee in yen
*/
long calc_baggage_fee(long total_gram) {
  long billable = calc_billable_gram(total_gram);
  // 2_300 * 1_300 / 1_000
  // 2_990_000 / 1_000
  // 2_990 円 for 2.3k gram (2.3 Kg)
  return billable * TARIF_BAGGAGE_PER_KG / GRAM_PER_KG;
}

/*
Convert yen to rupiah with fixed rate (1 yen = 110 IDR)

@param[in] yen Yen amount
@param[out] rupiah amount
*/
long to_rupiah(long yen) { return yen * KURS_YEN; }

/*
Calc discount, 5 percent only if rupiah total is more than 1 million

@param[in] total_rp Total in rupiah before discount
@param[out] discount in rupiah (0 if not eligible)
*/
long calc_discount(long total_rp) {
  if (total_rp <= DISCOUNT_THRESHOLD_RP)
    return 0;
  return apply_percent(total_rp, DISCOUNT_PERCENT);
}

/*
Calc grand total after discount

@param[in] total_rp Total in rupiah before discount
@param[out] rupiah to pay
*/
long calc_grand_total(long total_rp) {
  return total_rp - calc_discount(total_rp);
}

void calc_bill_functional(const struct CART *cart, struct BILL *out) {
  long price = 0;
  long fee = 0;
  long weight = 0;

  for (int i = 0; i < cart->count; i++) {
    const struct ITEM *item = &items[cart->lines[i].item_index];
    int qty = cart->lines[i].qty;

    price += calc_price(item, qty);
    fee += calc_fee(item, qty);
    weight += calc_total_weight(item, qty);
  }

  long baggage = calc_baggage_fee(weight);
  long total_yen = price + fee + baggage;
  long total_rp = to_rupiah(total_yen);

  out->price = price;
  out->fee = fee;
  out->weight = weight;
  out->baggage = baggage;
  out->total_yen = total_yen;
  out->total_rp = total_rp;
  out->discount = calc_discount(total_rp);
  out->pay = calc_grand_total(total_rp);
}
