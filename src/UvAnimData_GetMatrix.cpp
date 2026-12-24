#include "game/vec.h"
#include "game/uv_anim_data.h"

extern "C" {
typedef struct Key {
    int frame;
    float x, y, rot;
} Key;

typedef struct Track {
    int f0;
    float step;
} Track;

typedef struct Mat {
    float m[12];
    float x, y, z, w;
} Mat;

typedef struct Mat2 {
    float m[4];
} Mat2;

void UvAnimData_FindKeys(UvAnimData *, int, Key **, Key **, float);
void Vfpu_Mat4Identity(Mat *);
float Vfpu_Fabsf(float);
void Math_Lerp(float *, float, float, float);
void Vfpu_Mat2Identity(Mat2 *);
void sceVfpuMatrix2RotZ(Mat2 *, float, Mat2 *);
void Vfpu_Mat2TransformVec2(Vec2 *, Mat2 *, Vec2 *);

int UvAnimData_GetMatrix(UvAnimData *uvAnimData, int id, Mat *m, float t)
{
    Track *tr = (Track *)uvAnimData->data;
    if (!tr)
        return 0;
    {
        float z = 0.0f;
        float step = tr->step;
        Vec4 p;
        float rot = z;
        Key *a = 0;
        Key *b = 0;
        UvAnimData_FindKeys(uvAnimData, id, &a, &b, t);
        Vfpu_Mat4Identity(m);
        if (!a || !b)
            return 0;
        {
            Mat2 r;
            Vec2 d;
            Vec2 s;
            float u = Vfpu_Fabsf(b->frame * step - t - step);
            if (u != 0.0f)
                u /= step;
            p.x = 0.0f;
            p.y = 0.0f;
            p.z = 0.0f;
            p.w = 1.0f;
            if (a->rot != 0.0f || b->rot != 0.0f)
                Math_Lerp(&rot, a->rot, b->rot, u);
            if (a->x != 0.0f || b->x != 0.0f)
                Math_Lerp(&p.x, a->x, b->x, u);
            if (a->y != 0.0f || b->y != 0.0f)
                Math_Lerp(&p.y, a->y, b->y, u);
            Vfpu_Mat2Identity(&r);
            sceVfpuMatrix2RotZ(&r, rot, &r);
            s.x = p.x;
            s.y = p.y;
            Vfpu_Mat2TransformVec2(&d, &r, &s);
            m->x = d.x;
            m->y = d.y;
            return 1;
        }
    }
    return 0;
}
}
