#include "game/actor.h"
#include "game/field_obj.h"

struct LightBox {
    int type, color;
    char pad8[8];
    Vec3A lo, hi, position;
    float yaw;
};
struct LightBoxList {
    int count;
    char pad4[0xC];
    LightBox boxes[1];
};

extern "C" {
int Field_IsActive(void);
LightBoxList *BgField_GetLightBox(void);
void Actor_GetPos(Actor *, Vec3A *);
void Vfpu_Mat4Identity(Mat44A *);
void sceVfpuMatrix4RotY(Mat44A *, Mat44A *, float);
void func_08998CAC(Mat44A *, Mat44A *, Vec3A *);
int Box_ContainsPoint(Vec3A *, Vec3A *, Vec3A *, Mat44A *);
int Event_IsActive(void);
FieldObj *FieldObj_FindNearest(Vec3A *, int, int, float *);
int BgField_GetBaseAmbient(void);
}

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

extern "C" void Actor_UpdateLightTint(Actor *actor)
{
    bool inBox = false;
    float rate;
    int target;
    if (!Field_IsActive()) return;
    if (actor->tintMode) return;
    Vec3A pos;
    float dist;
    int color = actor->model.color, boxColor = color;
    if (BgField_GetLightBox()) {
        LightBoxList *list = BgField_GetLightBox();
        int count = list->count;
        if (count > 0) {
            Actor_GetPos(actor, &pos);
            LightBox *box = list->boxes;
            for (int i = 0; i < count; i++, box++) {
                if (box->type > 0 && box->type < 2) {
                    Mat44A matrix;
                    Vfpu_Mat4Identity(&matrix);
                    sceVfpuMatrix4RotY(&matrix, &matrix, box->yaw);
                    func_08998CAC(&matrix, &matrix, &box->position);
                    if (Box_ContainsPoint(&pos, &box->lo, &box->hi, &matrix)) {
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
        FieldObj *obj = FieldObj_FindNearest(((Vec3A *)&actor->position), 0x40001000, 0x10000, &dist);
        if (obj) {
            int flags = obj->flags;
            if ((flags & 0x1000) && (flags & 0x20)) usable = 0;
            else if ((flags & 0x40000000) && !(flags & 0x20)) usable = 0;
            if (dist < 1.25f && usable) {
                if (flags & 0x1000) target = 0xFFDCDCDC; else target = 0xFF9BDCDC;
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
