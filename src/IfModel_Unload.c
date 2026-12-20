struct O { char p[0x48]; int f48; int f4C; };
extern char *D_08A289B0[1]; extern char D_089B6420[1];
void LayoutRes_Unload(int); void TexBank_Free(int); void ResTable_Remove(int); void Mob_Delete(int); int sprintf(char *, const char *, ...); void Pak_Release(char *);
void IfModel_Unload(struct O *o){ char buf[256]; LayoutRes_Unload(0x44); TexBank_Free(0x10C); ResTable_Remove(0x1C); if (o->f48) Mob_Delete(o->f48); sprintf(buf, D_089B6420, D_08A289B0[o->f4C]); Pak_Release(buf); }
