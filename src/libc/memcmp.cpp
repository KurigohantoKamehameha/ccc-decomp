/* 0x0898CE90 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
extern "C" int memcmp(const void *m1, const void *m2, unsigned n){
  unsigned char *s1 = (unsigned char *) m1; unsigned char *s2 = (unsigned char *) m2; unsigned long *a1; unsigned long *a2;
  if (!(n < 4) && !(((long)s1 | (long)s2) & 3)) { a1 = (unsigned long *) s1; a2 = (unsigned long *) s2;
    while (n >= 4) { if (*a1 != *a2) break; a1++; a2++; n -= 4; }
    s1 = (unsigned char *) a1; s2 = (unsigned char *) a2; }
  while (n--) { if (*s1 != *s2) return *s1 - *s2; s1++; s2++; }
  return 0; }
