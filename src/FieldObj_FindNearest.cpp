#include "game/vec.h"
#include "game/field_obj.h"
#include "game/field_obj_list.h"
extern "C" {
void Vfpu_Vec3Sub(Vec3A *, const Vec3WA *, const Vec3WA *);
float Vfpu_Sqrtf(float);
float Vfpu_Fabsf(float);
}

inline void Copy(Vec3WA &o, const Vec3A &r)
{
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3A r;
    Vfpu_Vec3Sub(&r, &a, &b);
    Copy(o, r);
}

inline float Len(const Vec3WA &v)
{
    return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

extern "C" {
extern FieldObjList *g_FieldObjLists[4];
void *BgField_GetNavigation(void);
int NavGrid_GetDistance(void *, const Vec3WA *, const Vec3WA *);
}

extern "C" FieldObj *FieldObj_FindNearest(Vec3WA *pos, int mask, int excl, float *dist)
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
                int t = NavGrid_GetDistance(BgField_GetNavigation(), pos, &o->position);
                if (t == -1 || t < 4) {
                    Sub(n, *pos, o->position);
                    d = n;
                    len = Len(d);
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
