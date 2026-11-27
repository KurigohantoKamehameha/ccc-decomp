/* 0x08805B2C — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct G { char pad[0x24]; int cnt; };
extern "C" struct G D_08B5D228;
extern "C" int func_08805B2C(void){ int v = D_08B5D228.cnt++; if (!(v < 10000)) v = 0; return v; }
