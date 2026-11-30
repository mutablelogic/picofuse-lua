#include "runner.h"
#include <picofuse/sys.h>
#include <stdio.h>
#include <stdlib.h>

// Runs a WebAssembly module: it's loaded and instantiated, with what it imports
// from "picofuse", and its app_started() is called.
//
//   picofuse-wasm module.wasm

// The interpreter's stack for a module, and the module's heap besides its own
// memory: small, for a Pico
#define STACK_SIZE (16 * 1024)
#define HEAP_SIZE 0

///////////////////////////////////////////////////////////////////////////////
// GLOBALS

// What a module can import from "picofuse"
static NativeSymbol _natives[] = {
    {"sys_puts", (void *)runner_sys_puts, "($)", NULL},
};

///////////////////////////////////////////////////////////////////////////////
// PRIVATE METHODS

// A file's contents, in memory, or NULL
static uint8_t *_read(const char *path, uint32_t *size) {
  FILE *f = fopen(path, "rb");
  if (f == NULL) {
    return NULL;
  }
  uint8_t *buf = NULL;
  long n = 0;
  if (fseek(f, 0, SEEK_END) == 0 && (n = ftell(f)) > 0 && fseek(f, 0, SEEK_SET) == 0) {
    buf = malloc((size_t)n);
    if (buf != NULL && fread(buf, 1, (size_t)n, f) != (size_t)n) {
      free(buf);
      buf = NULL;
    }
  }
  fclose(f);
  *size = (uint32_t)n;
  return buf;
}

// Loads, instantiates, and starts a module: 0 when its app_started() returns
static int _run(uint8_t *buf, uint32_t size) {
  char error[128];
  wasm_module_t module = wasm_runtime_load(buf, size, error, sizeof(error));
  if (module == NULL) {
    sys_printf("picofuse-wasm: can't load the module: %s\n", error);
    return 1;
  }
  int status = 1;
  wasm_module_inst_t inst =
      wasm_runtime_instantiate(module, STACK_SIZE, HEAP_SIZE, error, sizeof(error));
  if (inst == NULL) {
    sys_printf("picofuse-wasm: can't instantiate the module: %s\n", error);
  } else {
    wasm_function_inst_t started = wasm_runtime_lookup_function(inst, "app_started");
    wasm_exec_env_t env = wasm_runtime_create_exec_env(inst, STACK_SIZE);
    if (started == NULL) {
      sys_printf("picofuse-wasm: the module has no app_started()\n");
    } else if (env == NULL) {
      sys_printf("picofuse-wasm: can't make an environment to run it in\n");
    } else if (!wasm_runtime_call_wasm(env, started, 0, NULL)) {
      sys_printf("picofuse-wasm: app_started(): %s\n", wasm_runtime_get_exception(inst));
    } else {
      status = 0;
    }
    if (env != NULL) {
      wasm_runtime_destroy_exec_env(env);
    }
    wasm_runtime_deinstantiate(inst);
  }
  wasm_runtime_unload(module);
  return status;
}

///////////////////////////////////////////////////////////////////////////////
// MAIN

int main(int argc, char **argv) {
  sys_init(argc, argv, 0, sys_stdio_none);
  if (argc != 2) {
    sys_printf("usage: picofuse-wasm module.wasm\n");
    sys_exit();
    return 2;
  }

  uint32_t size = 0;
  uint8_t *buf = _read(argv[1], &size);
  if (buf == NULL) {
    sys_printf("picofuse-wasm: can't read %s\n", argv[1]);
    sys_exit();
    return 1;
  }

  int status = 1;
  if (!wasm_runtime_init()) {
    sys_printf("picofuse-wasm: wasm_runtime_init failed\n");
  } else if (!wasm_runtime_register_natives("picofuse", _natives,
                                            sizeof(_natives) / sizeof(_natives[0]))) {
    sys_printf("picofuse-wasm: can't register picofuse's functions\n");
    wasm_runtime_destroy();
  } else {
    status = _run(buf, size);
    wasm_runtime_destroy();
  }
  free(buf);

  sys_exit();
  return status;
}
