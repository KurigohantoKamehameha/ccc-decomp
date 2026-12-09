struct Tx { int f0; int f4; void *f8; int fC; int f10; };
void func_08872898(struct Tx *, int, int, unsigned char);
int TexBank_Load(void *, int, int);
void func_0881E7E0(int a, int b, unsigned char c, unsigned char d){ struct Tx t; func_08872898(&t, a, b, c); if (t.f8) TexBank_Load(t.f8, t.f4, d); }
