struct O { char p[0x250]; int f250[4]; };
int MotionPak_AddRef(int); int MotionPak_Load(int, int);
int CharaData_GetMotionPak(struct O *o, int i, int *out, int a, unsigned char flag, unsigned char b){ int r = 1; if (o && !flag && o->f250[i]) { *out = MotionPak_AddRef(o->f250[i]); return r; } *out = MotionPak_Load(a, b); return r; }
