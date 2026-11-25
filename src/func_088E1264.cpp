/* 0x088E1264 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Runs func_088B9680 on the member at +0x50 while the object is in states 1-3. */
extern "C" int func_088E12E4(char *);
extern "C" void func_088B9680(char *);

extern "C" void func_088E1264(char *p)
{
    if (func_088E12E4(p))
        func_088B9680(p + 0x50);
}
