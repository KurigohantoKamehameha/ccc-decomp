#include "game/mem_funcs.h"
#include "game/sg_dir_funcs.h"

struct P2 {
    int a, b;
};
struct T;
extern "C" T *g_SgDir;
extern "C" P2 g_SgDirText;

bool SgDir_Open(int selection)
{
    if (!g_SgDir) {
        g_SgDirText.a = 0;
        g_SgDirText.b = 0;
        T *r = 0;
        T *p = (T *)Mem_New(0x220);
        if (p) {
            SgDir_Ctor((SgDir *)p, selection);
            r = p;
        }
        g_SgDir = r;
    }
    return g_SgDir != 0;
}
