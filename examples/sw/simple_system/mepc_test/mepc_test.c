

#include "simple_system_common.h"

volatile int foo;

void memory_access_fail(void) {
  puts("Test failed!\n");
  sim_halt();
}

/* Write foo once, then read it indefinitely, failing if the set value has changed */
void memory_access_loop(void) {
  foo = 0xdeadbeef;
  asm volatile("" ::: "memory");

  while (1) {
    asm volatile (
      "j .L%=.start;\n"

      ".L%=.fail:\n"
      "call memory_access_fail;\n"

      ".L%=.start:\n"
      "li t0, 0xdeadbeef;\n"
      "lw t1, %0;\n"
      "bne t0, t1, .L%=.fail;\n"
      : : "m"(foo) : "t0", "t1"
    );
  }
}

int main(int argc, char **argv) {
  // Enable periodic timer interrupt
  timer_enable(977);

  // Run the test loop
  memory_access_loop();

  return 0;
}
