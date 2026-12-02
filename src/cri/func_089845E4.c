int vsnprintf(char*, unsigned int, const char*, __builtin_va_list);
void func_089845E4(char* b, unsigned int n, const char* f, ...){ __builtin_va_list ap; __builtin_va_start(ap, f); vsnprintf(b, n, f, ap); __builtin_va_end(ap); }
