struct O { char p[0x48]; int f48; int f4C; };
extern char *D_08A289B0[1]; extern char D_089B6420[1];
void LayoutRes_Unload(int); void TexBank_Free(int); void func_088E5754(int); void func_088E59CC(int); int sprintf(char *, const char *, ...); void Pak_Release(char *);
void func_0887BC34(struct O *o){ char buf[256]; LayoutRes_Unload(0x44); TexBank_Free(0x10C); func_088E5754(0x1C); if (o->f48) func_088E59CC(o->f48); sprintf(buf, D_089B6420, D_08A289B0[o->f4C]); Pak_Release(buf); }
