struct E8 { int a; int b; };
struct G { char pad[0xC8]; E8 e[16]; };
extern "C" G D_08AF5E18; extern "C" int ItemParam_IndexOf(void);
extern "C" int func_08804978(void){ int i = ItemParam_IndexOf(); if (i != -1) return 0x63 - D_08AF5E18.e[i].a; return 0; }
