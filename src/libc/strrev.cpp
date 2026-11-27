/* 0x0898D758 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
extern "C" char *strrev(char *s){ int i, j; char c; for (j = 0; s[j]; j++); for (i = 0, j--; i < j; i++, j--) { c = s[i]; s[i] = s[j]; s[j] = c; } return s; }
