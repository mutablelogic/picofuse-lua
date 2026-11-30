// What picofuse gives a module: sys_puts() writes a NUL-terminated string,
// without a newline
extern "picofuse" fn sys_puts(str: [*:0]const u8) void;

// Called once the module's loaded
export fn app_started() void {
    sys_puts("hello, ");
    sys_puts("world\n");
    sys_puts("from Zig\n");
}
