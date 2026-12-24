#include "game/actor_funcs.h"
#include "game/field_obj.h"
#include "game/light_box.h"
#include "game/bg_field_funcs.h"
#include "game/box_funcs.h"
#include "game/event_funcs.h"
#include "game/field_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/vfpu_funcs.h"

inline void SetColor(Actor *actor, int color)
{
    actor->model.flags |= 0x80;
    actor->model.color = color;
}

inline void Mix(ActorColor &out, int from, int to, float rate)
{
    out.c.r = (int)((unsigned)(from >> 0 & 0xFF) + (int)((to >> 0 & 0xFF) - (unsigned)(from >> 0 & 0xFF)) * rate);
    out.c.g = (int)((unsigned)(from >> 8 & 0xFF) + (int)((to >> 8 & 0xFF) - (unsigned)(from >> 8 & 0xFF)) * rate);
    out.c.b = (int)((unsigned)(from >> 16 & 0xFF) + (int)((to >> 16 & 0xFF) - (unsigned)(from >> 16 & 0xFF)) * rate);
    out.c.a = 255;
}

void Actor_UpdateLightTint(Actor *actor)
{
    bool inBox = false;
    float rate;
    int target;
    if (!Field_IsActive())
        return;
    if (actor->tintMode)
        return;
    Vec3A pos;
    float dist;
    int color = actor->model.color, boxColor = color;
    if (BgField_GetLightBox()) {
        LightBoxList *list = (LightBoxList *)BgField_GetLightBox();
        int count = list->count;
        if (count > 0) {
            Actor_GetPos(actor, &pos);
            LightBox *box = list->boxes;
            for (int i = 0; i < count; i++, box++) {
                if (box->type > 0 && box->type < 2) {
                    Mat44A matrix;
                    Vfpu_Mat4Identity(&matrix);
                    sceVfpuMatrix4RotY(&matrix, &matrix, box->yaw);
                    Vfpu_Mat4Translate(&matrix, &matrix, &box->position);
                    if (Box_ContainsPoint((Vec3 *)&pos, (Vec3 *)&box->lo, (Vec3 *)&box->hi, &matrix)) {
                        boxColor = box->color;
                        inBox = true;
                    }
                }
            }
        }
    }
    if ((actor->options & 0x8000) && !Event_IsActive()) {
        ActorColor mixed;
        int phase = actor->safeTime % 40;
        if (phase < 20) {
            rate = phase / 20.0f;
            target = 0xFF969696;
        } else {
            rate = 1.0f - (phase - 20) / 20.0f;
            target = 0xFF00C8C8;
        }
        rate *= 0.15f;
        Mix(mixed, color, target, rate);
        SetColor(actor, mixed.v);
    } else {
        ActorColor mixed;
        int usable = 1;
        FieldObj *obj = FieldObj_FindNearest((Vec3WA *)((Vec3A *)&actor->position), 0x40001000, 0x10000, &dist);
        if (obj) {
            int flags = obj->flags;
            if ((flags & 0x1000) && (flags & 0x20))
                usable = 0;
            else if ((flags & 0x40000000) && !(flags & 0x20))
                usable = 0;
            if (dist < 1.25f && usable) {
                if (flags & 0x1000)
                    target = 0xFFDCDCDC;
                else
                    target = 0xFF9BDCDC;
                Mix(mixed, color, target, 0.15f);
                SetColor(actor, mixed.v);
                goto out;
            }
        }
        if (inBox) {
            if (boxColor != color) {
                target = boxColor;
                Mix(mixed, color, target, 0.15f);
                SetColor(actor, mixed.v);
            }
        } else if (color != BgField_GetBaseAmbient()) {
            int ambient = BgField_GetBaseAmbient();
            Mix(mixed, color, ambient, 0.15f);
            SetColor(actor, mixed.v);
        }
    }
out:;
}
