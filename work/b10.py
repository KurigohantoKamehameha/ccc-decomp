X = 'extern "C" '
CANDS = {
 'func_088E1918': [X+'char D_08A2E6F8[], D_08A2E75C[], D_08A2E630[], D_08A2E694[], D_08A2E7C0[], D_08A2E824[], D_08A2E888[];\n'+X+'void* func_088E1918(int i){ void* h = 0; if (i == 0) h = D_08A2E6F8; if (i == 1) h = D_08A2E75C; if (i == 2) h = D_08A2E630; if (i == 3) h = D_08A2E694; if (i == 4) h = D_08A2E7C0; if (i == 5) h = D_08A2E824; if (i == 6) h = D_08A2E888; return h; }'],
 'func_088E1C10': [X+'int strlen(const char*);\n'+X+'char* func_088E1C10(const char* s, char c){ int len, i; const char* p; if (!s) return 0; len = strlen(s); p = s + len; for (i = 0; i < len; i++) { if (*p == c) return (char*)p; p--; } return 0; }'],
 'func_088E1298': ['struct Obj { char pad[0x48]; int state; int pad2; char sub[1]; };\n'+X+'char D_1340058[];\n'+X+'void func_088B952C(void*, void*);\n'+X+'void func_0896C314(int);\n'+X+'void func_088BBB48(int);\n'+X+'void func_088E1298(Obj* o, int skip){ if (!skip) func_088B952C(o->sub, D_1340058 + 1); o->state = 1; func_0896C314(1); func_088BBB48(7); }'],
 'func_088E13F8': ['struct R8 { int w[8]; };\n'+X+'int func_088E13F8(const R8* s, R8* d){ if (s) { *d = *s; return 1; } return 0; }'],
 'func_088E3674': [X+'char* D_08A29768; char* D_08A2976C; char** D_08B64DE0; char D_08ABF17F[], D_08ADF17F[]; char* D_08B672D4;\n'+X+'void func_088E3674(int which){ if (which == 0) { D_08B64DE0 = &D_08A29768; D_08B672D4 = D_08ABF17F; } else if (which == 1) { D_08B64DE0 = &D_08A2976C; D_08B672D4 = D_08ADF17F; } }'],
 'func_088E36CC': [X+'int D_08AAF180[], D_08ABF180[]; int* D_08A29768; int* D_08A2976C; void func_088E3760(int*);\n'+X+'void func_088E36CC(void){ int* a = D_08AAF180; int* b; func_088E3760(a); b = D_08ABF180; func_088E3760(b); D_08A29768 = a; a[0] = 0; D_08A2976C = b; b[0] = 0; }'],
}
