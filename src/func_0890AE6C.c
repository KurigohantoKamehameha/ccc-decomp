typedef struct Key {
    int frame;
    float x, y, rot;
} Key;

typedef struct Track {
    int f0;
    float step;
} Track;

typedef struct Obj {
    char pad0[0x1C];
    Track *track;
} Obj;

typedef struct Mat {
    float m[12];
    float x, y, z, w;
} Mat;

typedef struct Mat2 {
    float m[4];
} Mat2;

typedef struct Vec2 {
    float x, y;
} Vec2;

typedef struct Pos {
    float x, y, z, w;
} Pos;

void func_0890ADAC(Obj *, int, Key **, Key **, float);
void Vfpu_Mat4Identity(Mat *);
float func_089991EC(float);
void func_0891A0B0(float *, float, float, float);
void func_08998ACC(Mat2 *);
void sceVfpuMatrix2RotZ(Mat2 *, float, Mat2 *);
void func_08998AEC(Vec2 *, Mat2 *, Vec2 *);

int func_0890AE6C(Obj *o, int id, Mat *m, float t) {
    Track *tr = o->track;
    if (!tr) return 0;
    {
        float z = 0.0f;
        float step = tr->step;
        Pos p;
        float rot = z;
        Key *a = 0;
        Key *b = 0;
        func_0890ADAC(o, id, &a, &b, t);
        Vfpu_Mat4Identity(m);
        if (!a || !b) return 0;
        {
            Mat2 r;
            Vec2 d;
            Vec2 s;
            float u = func_089991EC(b->frame * step - t - step);
            if (u != 0.0f) u /= step;
            p.x = 0.0f;
            p.y = 0.0f;
            p.z = 0.0f;
            p.w = 1.0f;
            if (a->rot != 0.0f || b->rot != 0.0f) func_0891A0B0(&rot, a->rot, b->rot, u);
            if (a->x != 0.0f || b->x != 0.0f) func_0891A0B0(&p.x, a->x, b->x, u);
            if (a->y != 0.0f || b->y != 0.0f) func_0891A0B0(&p.y, a->y, b->y, u);
            func_08998ACC(&r);
            sceVfpuMatrix2RotZ(&r, rot, &r);
            s.x = p.x;
            s.y = p.y;
            func_08998AEC(&d, &r, &s);
            m->x = d.x;
            m->y = d.y;
            return 1;
        }
    }
    return 0;
}
