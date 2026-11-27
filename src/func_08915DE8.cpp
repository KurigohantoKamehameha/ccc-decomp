/* 0x08915DE8 — matches SNC 1.2.7503.0 -O2 CPP. */
extern "C" void func_08916E4C(void *, int *);
extern "C" int func_08915DE8(void *a){ int st; func_08916E4C(a, &st); if (st & 0x20) return 1; return -1; }
