#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
extern int D_08AF1458; extern REF(void) D_08AF145C; extern char D_08A23140[UNSIZED], D_08A2316C[UNSIZED], D_08A23178[UNSIZED];
void func_089848EC(int, const char*); void func_08984A78(int, const char*, int); int func_08978558(int); void memset(void*, int, Addr); int func_08978BF8(void); void* func_08984BEC(int, int, void*, int); int func_08978C00(void); void criFsIo_Finalize(void);
void criFsIo_Initialize(int n, void* work, int size){
 int x;
 if (D_08AF1458) { func_089848EC(0, D_08A23140); return; }
 D_08AF1458 = 1;
 if (size < func_08978558(n)) { func_08984A78(0, D_08A2316C, -3); criFsIo_Finalize(); return; }
 if (work == 0 || size < 1) return;
 memset(work, 0, size);
 x = func_08978BF8(); if (x < 24) x = 24;
 D_08AF145C = func_08984BEC(x, n, work, size);
 if (func_08978C00() != 0) { func_089848EC(0, D_08A23178); criFsIo_Finalize(); } }
