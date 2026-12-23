struct E16 { int id; int a; int f8; int c; };
extern "C" E16 g_TexBankEntries[128];
extern "C" E16* TexBank_FindFree(int* out){ int i; E16* e; for (i = 0, e = g_TexBankEntries; i < 128; i++, e++) { if (e->id == -1 && e->f8 == 0) break; } if (i == 128) return 0; if (out) *out = i; return e; }
