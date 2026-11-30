#include "runner.h"
#include <picofuse/sys.h>

void runner_sys_puts(wasm_exec_env_t env, const char *str) {
  (void)env;
  sys_puts(str);
}
