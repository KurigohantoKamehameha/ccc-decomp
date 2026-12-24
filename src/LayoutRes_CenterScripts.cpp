#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_globals.h"

extern "C" {

int LayoutRes_CenterScripts(int id)
{
    LayoutRes *res = LayoutRes_Find(id);
    if (res) {
        int i = 0;
        if (i < res->count) {
            do {
                Script *script = &res->scripts[i];
                if (script) {
                    Vec3A v;
                    v.x = g_ScreenCenter.x;
                    v.y = g_ScreenCenter.y;
                    v.z = g_ScreenCenter.z;
                    Mob_MoveRootParts(script, &v);
                }
                ++i;
            } while (i < res->count);
        }
        return 1;
    }
    return 0;
}
}
