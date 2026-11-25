/* 0x088E0DEC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * True if s is one of n strings in a table (strcmp). */
extern "C" int strcmp(const char*, const char*);
extern "C" int func_088E0DEC(const char* s, const char** tab, int n){ int i; for (i = 0; i < n; i++) { if (strcmp(s, tab[i]) == 0) return 1; } return 0; }
