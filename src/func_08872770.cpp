/* 0x08872770 — matches SNC 1.2.7503.0 -O2 CPP. */
struct N { int id; const char *name; int x; };
extern "C" N D_089B3B30[1]; extern "C" void func_0898D2BC(void *, int, int); extern "C" void func_088E4210(const char *, char *);
extern "C" void func_088E430C(char *, char *); extern "C" int strcmp(const char *, const char *);
extern "C" int func_08872770(const char *s){ char b[0x100]; int r = -1; func_0898D2BC(b, 0, 0xFF); func_088E4210(s, b); func_088E430C(b, b); for (unsigned i = 0; i < 0x6E; i++) { if (strcmp(b, D_089B3B30[i].name) == 0) { r = D_089B3B30[i].id; break; } } return r; }
