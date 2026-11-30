#include <picofuse-wasm/picofuse.h>

// app_started(), called once the module's loaded, writes with sys_puts(): one
// line in pieces, without a newline of its own, then another
void app_started(void) {
  sys_puts("hello, ");
  sys_puts("world\n");
  sys_puts("from C\n");
}
