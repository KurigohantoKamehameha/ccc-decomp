struct O { char p[0x270]; int f270; };
int UvAnimPak_AddRef(int, int); int UvAnimPak_Load(int, void *);
int CharaData_GetUvAnimPak(struct O *o, int *out, int a, unsigned char flag){ int r = 1; if (o && !flag && o->f270) { *out = UvAnimPak_AddRef(o->f270, a); return r; } *out = UvAnimPak_Load(a, 0); return r; }
