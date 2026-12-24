#include "game/mem_funcs.h"
#include "game/mission_funcs.h"

struct P2 {
    int a, b;
};
struct T;
extern "C" T *g_Mission;
extern "C" P2 g_MissionText;
extern "C" void Mission_Ctor(T *, int);

bool Mission_Open(int a)
{
    if (!g_Mission) {
        g_MissionText.a = 0;
        g_MissionText.b = 0;
        T *r = 0;
        T *p = (T *)Mem_New(0xE0);
        if (p) {
            Mission_Ctor(p, a);
            r = p;
        }
        g_Mission = r;
    }
    return g_Mission != 0;
}
