struct R { int a; int b; int c; int d; int e; };
extern "C" void func_08872898(struct R *, int, int, unsigned char);
extern "C" void TexBank_Free(int);
extern "C" void func_0881E82C(int a, int b, unsigned char c){ struct R r; func_08872898(&r, a, b, c); if (r.c) TexBank_Free(r.b); }
