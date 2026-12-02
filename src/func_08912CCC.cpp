struct O { char pad[0x468]; int a[0x32F6]; };
extern "C" int func_08910440(int);
extern "C" int func_08912CCC(O* o, int i){ int id; if (i < 0 || i >= 0x32F6) return 0; id = o->a[i]; if (id == -1) return 0; if (func_08910440(id)) return 1; return 0; }
