#include "game/funcs.h"
#include "game/protos.h"
typedef struct S140 {
    int f0[0x23];
} S140;
void func_08968714(int, int, int, int);
void func_08925288(int);
void func_08925340(int);
void func_0896879C(S140 *);
void func_0884C75C(S140 *);
void func_089253A8(int a0, int a1, int a2, int a3, int a4, int a5) {
    S140 b; S140 a;
    func_08968714(a0, a1, a2, a3);
    func_08925288(a4);
    func_08925340(a5);
    GameState_Set(0);
    func_0896879C(&a);
    b = a;
    func_0884C75C(&b);
}
