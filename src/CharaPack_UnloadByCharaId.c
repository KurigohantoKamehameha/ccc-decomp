struct E { int f0; char p[0x78]; int f7C; char q[0xC0 - 0x80]; };
extern struct E *D_08B64450;
void CharaPack_Release(struct E *);
void CharaPack_UnloadByCharaId(int id){ int i; for (i = 0; i < 50; i++) { struct E *e = &D_08B64450[i]; if (e->f0 && e->f7C == id) CharaPack_Release(e); } }
