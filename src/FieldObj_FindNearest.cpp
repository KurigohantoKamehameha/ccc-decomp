#include "game/vec.h"
#include "game/field_obj.h"
#include "game/field_obj_list.h"
#include "game/bg_field_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/nav_grid_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/field_obj_globals.h"
#include "game/vec_ops.h"

using namespace vec_ops;
FieldObj *FieldObj_FindNearest(Vec3WA *pos, int mask, int excl, float *dist)
{
    Vec3WA d;
    Vec3WA n;
    Vec3WA *pn = &n;
    float best = 99999.0f;
    FieldObj *ret = 0;
    for (int i = 0; i < 4; i++) {
        FieldObjNode *h = &g_FieldObjLists[i]->head;
        for (FieldObjNode *it = h->next; it != &g_FieldObjLists[i]->head; it = it->next) {
            FieldObj *o = it->obj;
            if ((o->flags & mask) && !(o->flags & excl)) {
                float len;
                int t = NavGrid_GetDistance((NavGrid *)BgField_GetNavigation(), pos, &o->position);
                if (t == -1 || t < 4) {
                    Sub(n, *pos, o->position);
                    d = n;
                    len = Length(d);
                } else {
                    len = (float)(t * 4);
                }
                if (len < best) {
                    best = len;
                    ret = o;
                }
            }
        }
    }
    if (dist)
        *dist = best;
    return ret;
}
