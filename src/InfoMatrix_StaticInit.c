struct A { int f0; int f4; int a[8]; int b[8]; };
extern struct A D_08B64FA8;
extern float D_08A289D0[2]; extern float D_089BB8B0;
void InfoMatrix_StaticInit(void){ int i; D_08B64FA8.f0 = 0; D_08B64FA8.f4 = 0; for (i = 0; i < 8; i++) { D_08B64FA8.a[i] = 0; D_08B64FA8.b[i] = 0; } D_08A289D0[0] = D_089BB8B0; D_08A289D0[1] = D_089BB8B0; }
