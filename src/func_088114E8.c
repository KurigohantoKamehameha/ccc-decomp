struct O { int a; int f4; char p[0x6C - 8]; float f6C; float f70; };
int func_088FD0A0(int, int); void func_088FCBF0(int, int, float *); float func_089195BC(float *);
void func_088114E8(struct O *o){ float m[16]; int k = func_088FD0A0(o->f4, 2); func_088FCBF0(o->f4, k, m); o->f6C = func_089195BC(m) * 57.29578f; o->f70 = 0.0f; }
