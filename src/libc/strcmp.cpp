/* 0x0898D4A0 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
extern "C" int strcmp(const char *s1, const char *s2){ while (*s1 != 0 && *s1 == *s2) { s1++; s2++; } return (*(unsigned char *) s1) - (*(unsigned char *) s2); }
