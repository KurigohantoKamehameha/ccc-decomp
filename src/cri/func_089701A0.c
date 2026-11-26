/* 0x089701A0 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
int func_089845C8(const char*);
void func_089701A0(const char* s, int* acc){ int n = 0x100; if (s) n = func_089845C8(s) + 1; *acc += n + 0x178; }
