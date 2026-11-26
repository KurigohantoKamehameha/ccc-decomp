PRE = 'extern "C" {\n'
E = '\n}\n'
CANDS = {
 'func_088E0DB0': ['char D_08B65670[]; char D_08A29668[]; void func_0893A6CC(void); void func_08988594(void*, int, int, void(*)(void)); void func_08987F38(void*);\nvoid func_088E0DB0(void){ func_08988594(D_08B65670, 0x20, 0xE0, func_0893A6CC); func_08987F38(D_08A29668); }'+E],
 'func_088E11BC': ['int D_08A296E8;\nint func_088E11BC(void){ return D_08A296E8; }'+E],
 'func_088E1264': ['int func_088E12E4(char*); void func_088B9680(char*);\nvoid func_088E1264(char* p){ if (func_088E12E4(p)) func_088B9680(p + 0x50); }'+E],
 'func_088E12E4': ['int func_088E12E4(char* p){ int v = *(int*)(p + 0x48); return v > 0 && v < 4; }'+E,
                   'int func_088E12E4(char* p){ switch (*(int*)(p + 0x48)) { case 1: case 2: case 3: return 1; } return 0; }'+E,
                   'int func_088E12E4(char* p){ int v = *(int*)(p + 0x48); if (v <= 0) return 0; if (v < 4) return 1; return 0; }'+E],
 'func_088E1318': ['void func_0896C314(int);\nvoid func_088E1318(char* p){ *(int*)(p + 0x48) = 0; func_0896C314(0); }'+E],
 'func_088E1338': ['int* func_088E1338(int* p){ p[0]=0; p[1]=0; p[2]=4; p[3]=0; p[4]=0x20; p[5]=0; p[6]=0; p[7]=0; return p; }'+E],
 'func_088E1368': ['void func_088E1B34(void*);\nvoid func_088E1368(void* p, int flag){ if (p && (flag & 1)) func_088E1B34(p); }'+E,
                   'void func_088E1B34(void*);\nvoid func_088E1368(void* p, int flag){ if (p) { if (flag & 1) func_088E1B34(p); } }'+E],
 'func_088E1394': ['void func_0898D2BC(void*, int, int);\nint* func_088E1394(int* p){ p[0] = 0; func_0898D2BC(p + 1, 0, 0x7C); return p; }'+E],
 'func_088E161C': ['void func_088E161C(void){}'+E],
 'func_088E16C8': ['int D_08A296F0; int D_08A296F4; int sceKernelVolatileMemUnlock(int);\nvoid func_088E16C8(void){ D_08A296F0 = 0; D_08A296F4 = 0; sceKernelVolatileMemUnlock(0); }'+E],
 'func_088E16F4': ['int D_08A296F0;\nint func_088E16F4(void){ return D_08A296F0 != 0; }'+E],
 'func_088E1704': ['char* func_088E1704(char* p, int i){ return p + 0x10 + *(unsigned short*)(p + 0xC) * i; }'+E],
}
