/* 0x08804978 — matches SNC 1.2.7503.0 -O2 CPP. */
struct E8 { int a; int b; };
struct G { char pad[0xC8]; E8 e[16]; };
extern "C" G D_08AF5E18; extern "C" int func_0880479C(void);
extern "C" int func_08804978(void){ int i = func_0880479C(); if (i != -1) return 0x63 - D_08AF5E18.e[i].a; return 0; }
