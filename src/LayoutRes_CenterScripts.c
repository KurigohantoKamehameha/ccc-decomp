#include "game/layout_funcs.h"

extern Vec3A D_08B65520;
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
                    v.x = D_08B65520.x;
                    v.y = D_08B65520.y;
                    v.z = D_08B65520.z;
                    Mob_MoveRootParts(script, &v);
                }
                ++i;
            }
            while (i < res->count);
        }
        return 1;
    }
    return 0;
}
