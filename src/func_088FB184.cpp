#include "game/funcs.h"
#include "game/protos.h"
extern "C" char D_08ADF190[];
extern "C" void func_088FEE00(void*);
extern "C" void func_088FB404(void*);
extern "C" void* func_088FB184(void* o){ Vfpu_Mat4Identity(D_08ADF190); func_088FEE00(o); func_088FB404(o); return o; }
