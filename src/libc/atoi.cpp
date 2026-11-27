/* 0x0898C730 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
extern "C" int strtol(int, int, int);
extern "C" int atoi(int p0){ int r0 = strtol(p0, 0, 0xA); return r0; }
