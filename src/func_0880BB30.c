struct O { char p[0x3F0]; char f3F0[0x1BA8 - 0x3F0]; int f1BA8; };
void sceGuFog(float, float, unsigned int); void func_0899699C(int); void func_088FE990(void *, float, float, unsigned int); void func_088FDA90(void *, int);
void func_0880BB30(struct O *o){ float n = 0.0f, f = 1000.0f; unsigned int c = 0xFFFFFF; if (o->f1BA8 > 0) { sceGuFog(n, f, c); func_0899699C(7); func_088FE990(o->f3F0, n, f, c); func_088FDA90(o->f3F0, 0x10000); } }
