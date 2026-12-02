extern "C" int D_08AAF180[], D_08ABF180[]; extern "C" int* D_08A29768; extern "C" int* D_08A2976C; extern "C" void func_088E3760(int*);
extern "C" void Gfx_FlushDisplayLists(void){ int* a = D_08AAF180; int* b; func_088E3760(a); b = D_08ABF180; func_088E3760(b); D_08A29768 = a; a[0] = 0; D_08A2976C = b; b[0] = 0; }
