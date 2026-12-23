struct E16 { int id; int a; int f8; int c; };
extern "C" int g_TexBankSlots[0x400];
extern "C" E16 g_TexBankEntries[128];
extern "C" E16* TexBank_Get(int id){ int k; if (id == -1 || id < 0 || id >= 0x400) return 0; k = g_TexBankSlots[id]; if (k == -1) { int i; E16* e; for (i = 0, e = g_TexBankEntries; i < 128; i++, e++) { if (e->id == id) return e; } return 0; } return &g_TexBankEntries[k]; }
