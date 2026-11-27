/* 0x0898D4D4 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
extern "C" char *strcpy(char *d, const char *s){ char *r = d; while ((*d++ = *s++)); return r; }
