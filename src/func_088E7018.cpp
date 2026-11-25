/* 0x088E7018 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Registers callback func_089A4F5C with a 0x100 x 0x10 work area. */
extern "C" char D_08B68AD8[];
extern "C" void func_089A4F5C(void);
extern "C" void func_08988594(void*, int, int, void (*)(void));
extern "C" void func_088E7018(void){ func_08988594(D_08B68AD8, 0x100, 0x10, func_089A4F5C); }
