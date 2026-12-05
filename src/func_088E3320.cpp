struct M { float m[16]; };
extern "C" M D_08AAE900[];
extern "C" M* D_08A29724;
extern "C" void func_088E3204(M*);
extern "C" void sceVfpuMemcpy(void*, const void*, int);
extern "C" void func_088E3320(M* m){ if (D_08A29724 < D_08AAE900 + 32) { D_08A29724++; sceVfpuMemcpy(D_08A29724, m, 0x40); func_088E3204(m); } else { func_088E3204(m); } }
