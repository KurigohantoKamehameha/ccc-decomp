/* 0x0898D444 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
extern "C" char *strcat(char *d, const char *s){ char *r = d; while (*d) d++; while ((*d++ = *s++)); return r; }
