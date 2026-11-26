/* 0x089785A0 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
extern int D_08AF1458; extern void* D_08AF145C; extern char D_08A23140[1], D_08A2316C[1], D_08A23178[1];
void func_089848EC(int, const char*); void func_08984A78(int, const char*, int); int func_08978558(int); void func_0898D2BC(void*, int, int); int func_08978BF8(void); void* func_08984BEC(int, int, void*, int); int func_08978C00(void); void criFsIo_Finalize(void);
void criFsIo_Initialize(int n, void* work, int size){
 int x;
 if (D_08AF1458) { func_089848EC(0, D_08A23140); return; }
 D_08AF1458 = 1;
 if (size < func_08978558(n)) { func_08984A78(0, D_08A2316C, -3); criFsIo_Finalize(); return; }
 if (work == 0 || size < 1) return;
 func_0898D2BC(work, 0, size);
 x = func_08978BF8(); if (x < 24) x = 24;
 D_08AF145C = func_08984BEC(x, n, work, size);
 if (func_08978C00() != 0) { func_089848EC(0, D_08A23178); criFsIo_Finalize(); } }
