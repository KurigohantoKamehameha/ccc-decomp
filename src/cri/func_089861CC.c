/* 0x089861CC — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
struct E { int f0; const char* f4; char p[0x20]; }; struct T { char p[0x2C]; unsigned short h2C; char q[6]; struct E* f34; }; int strcmp(const char*, const char*);
int func_089861CC(struct T* t, const char* name){ int i; for (i = 0; i < t->h2C; i++) { if (strcmp(name, t->f34[i].f4) == 0) break; } if (i == t->h2C) return -1; return i; }
