/**
 * @file picofuse.h
 * @brief What a WebAssembly module, run by picofuse-wasm, imports and exports.
 *
 * A module exports app_started(), which is called once it's loaded, and imports
 * picofuse's functions, such as sys_puts(). Build it for wasm32 with clang,
 * without a C library:
 *
 * \code
 * clang --target=wasm32 -O2 -nostdlib -I include -Wl,--no-entry \
 *   -Wl,-z,stack-size=8192 -Wl,--initial-memory=65536 -o app.wasm app.c
 * \endcode
 */
#pragma once

#ifndef __wasm__
#error "picofuse-wasm/picofuse.h is for a WebAssembly module"
#endif

/** @brief A function the module imports from picofuse. */
#define PICOFUSE_IMPORT(name) __attribute__((import_module("picofuse"), import_name(#name)))

/** @brief A function the module exports to picofuse, such as app_started(). */
#define PICOFUSE_EXPORT(name) __attribute__((export_name(#name)))

/**
 * @brief Writes a string, without a newline, and flushes it.
 */
void sys_puts(const char *str) PICOFUSE_IMPORT(sys_puts);

/**
 * @brief Called once the module's loaded: the module defines it.
 */
void app_started(void) PICOFUSE_EXPORT(app_started);
