#include "wasm_export.h"
#include <picofuse/sys.h>

int main(int argc, char **argv) {
  sys_init(argc, argv, 0, sys_stdio_none);

  if (!wasm_runtime_init()) {
    sys_printf("wasm_runtime_init failed\n");
    return 1;
  }
  sys_printf("picofuse-wasm: runtime started\n");
  wasm_runtime_destroy();

  sys_exit();
  return 0;
}
