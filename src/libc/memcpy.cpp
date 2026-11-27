/* 0x0898CF24 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
extern "C" void *memcpy(void *dst0, const void *src0, unsigned len0){
  char *dst = (char *) dst0; const char *src = (const char *) src0; long *aligned_dst; const long *aligned_src; unsigned len = len0;
  if (!(len < 16) && !(((long)src | (long)dst) & 3)) { aligned_dst = (long *) dst; aligned_src = (const long *) src;
    while (len >= 16) { *aligned_dst++ = *aligned_src++; *aligned_dst++ = *aligned_src++; *aligned_dst++ = *aligned_src++; *aligned_dst++ = *aligned_src++; len -= 16; }
    while (len >= 4) { *aligned_dst++ = *aligned_src++; len -= 4; }
    dst = (char *) aligned_dst; src = (const char *) aligned_src; }
  while (len--) *dst++ = *src++;
  return dst0; }
