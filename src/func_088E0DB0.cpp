/* 0x088E0DB0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Registers a callback (func_0893A6CC) with a 0x20 x 0xE0 work area, then initialises D_08A29668. */
extern "C" char D_08B65670[];
extern "C" char D_08A29668[];
extern "C" void func_0893A6CC(void);
extern "C" void func_08988594(void *, int, int, void (*)(void));
extern "C" void func_08987F38(void *);

extern "C" void func_088E0DB0(void)
{
    func_08988594(D_08B65670, 0x20, 0xE0, func_0893A6CC);
    func_08987F38(D_08A29668);
}
