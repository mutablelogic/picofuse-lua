# picofuse-lua

An experiment in running Lua 5.5 scripts on picofuse. A work in progress.

- `picofuse-lua script.lua [args...]` runs the script. Its chunk is the program, and gets the arguments as `...`.
- Scripts get the base, coroutine, table, string, math and utf8 libraries. Not io, os, package or debug: picofuse is the system.
- `sys.puts(str)` writes a string without a newline. `print` writes through it too.
- Lua is a submodule in `third_party/lua`, at v5.5.1. See NOTICE.md for its licence.

## Build

Needs picofuse installed (default `/opt/picofuse`):

```sh
git submodule update --init
make test
```
