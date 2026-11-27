/* 0x0898D518 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
extern "C" int strlen(const char *str){ const char *start = str; while (*str) str++; return str - start; }
