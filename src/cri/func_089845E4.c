/* 0x089845E4 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
int vsnprintf(char*, unsigned int, const char*, __builtin_va_list);
void func_089845E4(char* b, unsigned int n, const char* f, ...){ __builtin_va_list ap; __builtin_va_start(ap, f); vsnprintf(b, n, f, ap); __builtin_va_end(ap); }
