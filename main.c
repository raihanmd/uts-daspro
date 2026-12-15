#ifdef USE_PROCEDURAL
#include "./procedural/procedural.c"
#else
#include "./functional/functional.c"
#endif

#include "./bill.c"
#include "./cli.c"
#include "./data.c"

int main(void) {
  main_loop();
  return 0;
}