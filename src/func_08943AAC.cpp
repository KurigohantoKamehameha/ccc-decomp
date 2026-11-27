/* 0x08943AAC — matches SNC 1.2.7503.0 -O2 CPP. */
struct G { char pad[0x100]; char *p; char pad2[0xC]; char a[0x40]; char b[4]; };
extern "C" struct G D_08B6C790;
extern "C" void *func_089407B4(void *);
extern "C" void func_08998BFC(void *, void *, void *);
extern "C" void func_08943AAC(void){ char buf[0x40]; void *r = func_089407B4(buf); func_08998BFC(D_08B6C790.b, r, D_08B6C790.p + 0x10); }
