PRE = 'extern "C" {\n'
E = '\n}\n'
CANDS = {
 'func_088E2CD4': ['void func_08996204(void); extern int D_08A29758;\nvoid func_088E2CD4(void){ func_08996204(); D_08A29758++; }'+E],
 'func_088E3150': ['extern char D_08A2E900[]; void func_08995C68(int, void*, int);\nvoid func_088E3150(void){ func_08995C68(0, D_08A2E900, 0x80000); }'+E],
 'func_088E3178': ['void func_08996680(void); void func_08996750(int, int);\nvoid func_088E3178(void){ func_08996680(); func_08996750(0, 0); }'+E],
 'func_088E3204': ['void sceGuSetMatrix(int, const float*);\nvoid func_088E3204(const float* m){ sceGuSetMatrix(2, m); }'+E],
 'func_088E3224': ['extern float D_08AAF100[16]; void memcpy_fast(void*, const void*, int); void sceGuSetMatrix(int, const float*);\nvoid func_088E3224(const float* m){ memcpy_fast(D_08AAF100, m, 0x40); sceGuSetMatrix(0, m); }'+E],
 'func_088E3264': ['extern float D_08AAF140[16]; void memcpy_fast(void*, const void*, int); void sceGuSetMatrix(int, const float*);\nvoid func_088E3264(const float* m){ memcpy_fast(D_08AAF140, m, 0x40); sceGuSetMatrix(1, m); }'+E],
 'func_088E32A4': ['extern char D_08AAE900[]; extern void* D_08A29724; void func_08998B70(void*);\nvoid func_088E32A4(void){ D_08A29724 = D_08AAE900; func_08998B70(D_08AAE900); }'+E],
 'func_088E34AC': ['extern char D_EC000[]; extern char* D_08A2975C; char* sceGeEdramGetAddr(void); void func_088E34E0(void);\nvoid func_088E34AC(void){ D_08A2975C = D_EC000 + (int)sceGeEdramGetAddr(); func_088E34E0(); }'+E,
                   'extern char D_EC000[]; extern char* D_08A2975C; char* sceGeEdramGetAddr(void); void func_088E34E0(void);\nvoid func_088E34AC(void){ D_08A2975C = sceGeEdramGetAddr() + (int)D_EC000; func_088E34E0(); }'+E],
 'func_088E34E0': ['extern char* D_08A2975C; extern char D_08B67270[]; extern const char D_089BE0B0[]; void func_0890E758(char*, void*, const char*, int, int);\nvoid func_088E34E0(void){ func_0890E758(D_08A2975C, D_08B67270, D_089BE0B0, 0xE0000, 0); }'+E],
 'func_088E3518': ['extern char D_08B67270[]; extern char D_FFFFF[]; void* func_0890E784(void*, unsigned int, int, int, const char*, int);\nvoid* func_088E3518(unsigned int size, const char* file, int line){ return func_0890E784(D_08B67270, size, (int)D_FFFFF, 0x10, file, line); }'+E],
 'func_088E3550': ['extern char D_08B67270[]; void func_0890E7CC(void*, void*);\nvoid func_088E3550(void* p){ func_0890E7CC(D_08B67270, p); }'+E],
 'func_088E3574': ['extern char D_08B67270[]; int func_0890E7E8(void*);\nint func_088E3574(void){ return func_0890E7E8(D_08B67270); }'+E],
 'func_088E3594': ['int func_0890C2E0(int, int);\nint func_088E3594(int a){ return func_0890C2E0(a, 0x10); }'+E],
 'func_088E35B0': ['extern int D_08B64DE0; extern int D_08B672D4; extern char D_08AAF180[]; extern char D_08ABF180[]; extern char* D_08A29768; extern char* D_08A2976C;\nvoid func_088E35B0(void){ D_08B64DE0 = 0; D_08B672D4 = 0; D_08A29768 = D_08AAF180; D_08A2976C = D_08ABF180; }'+E],
 'func_088E35E4': ['void sceGuTexMapMode(int, int, int);\nint* func_088E35E4(int* p){ sceGuTexMapMode(p[1], p[2], p[3]); return p + 4; }'+E],
 'func_088E3618': ['void sceGuTexProjMapMode(int);\nint* func_088E3618(int* p){ sceGuTexProjMapMode(p[1]); return p + 2; }'+E],
}
