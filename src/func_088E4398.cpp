struct S { int id; int a, b, c, d, e; };
extern "C" S D_08B672D8[256];
extern "C" int func_088E4398(void){ int i; for (i = 0; i < 256; i++) { D_08B672D8[i].id = -1; D_08B672D8[i].a = 0; D_08B672D8[i].b = 0; D_08B672D8[i].c = 0; D_08B672D8[i].d = 0; D_08B672D8[i].e = 0; } return 1; }
