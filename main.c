#include "./data.c"
#include "./functional/functional.c"

int main() {
  int item_count = sizeof(items) / sizeof(items[0]);

  for (int i = 0; i < item_count; i++) {
    print_item_summary(items[i]);
  }
}
