/* 0x08943A80 — matches SNC 1.2.7503.0 -O2 CPP. */
struct G { char pad[0x100]; char *p; char pad2[0xC]; char a[0x40]; char b[4]; };
extern "C" struct G D_08B6C790;
extern "C" void func_08998C74(void *, void *);
extern "C" void func_08943A80(void){ func_08998C74(D_08B6C790.a, D_08B6C790.p + 0x10); }
