struct O { unsigned int f0; char p[0x44]; int f48; void *f4C; char q[0x28]; int f78; void *f7C; void *f80; int f84; void *f88; char r[0x48]; struct O *fD4; };
extern char func_0893A76C[];
void Script_Run(struct O *); void func_088E1B68(void *); void __vec_delete(void *, int, int, void *, int, int); void File_Free(void *);
void func_0893A9B0(struct O *o){ if (o->fD4 == o) { Script_Run(o); if (o->f4C) { if (!(o->f0 & 0x40)) func_088E1B68(o->f4C); o->f48 = 0; o->f4C = 0; o->f0 &= ~0x40; } if (o->f88) { if (!(o->f0 & 0x20)) __vec_delete(o->f88, -1, 0x1E0, 0, 1, 0); o->f84 = 0; o->f88 = 0; o->f0 &= ~0x20; } if (o->f7C) { __vec_delete(o->f7C, -1, 0xE0, func_0893A76C, 1, 0); o->f7C = 0; o->f78 = 0; } if (o->f80) { if (!(o->f0 & 2)) File_Free(o->f80); o->f80 = 0; o->f0 &= ~2; } o->fD4 = 0; } }
