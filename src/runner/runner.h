#pragma once
#include "wasm_export.h"

// The functions a module imports from "picofuse", which the runner registers

// sys_puts(str): writes a string, which WAMR has checked is in the module's
// memory, without a newline
void runner_sys_puts(wasm_exec_env_t env, const char *str);
