#define GE(op, v) ((op) << 24 | ((v) & 0xFFFFFF))
#define GEI(op, v) ((op) << 24 | (v))
typedef struct Mat { char pad[0x20]; unsigned int diffuse; unsigned int specular; char pad28[4]; int tex; unsigned int flags; char pad34[8]; } Mat;
typedef struct Tex { char pad[0x18]; } Tex;
typedef struct Model { char pad[0x14]; Mat *mats; } Model;
typedef struct Obj { unsigned int flags; Model *model; char pad8[0x140 - 8]; Tex *texs; } Obj;
typedef union GeFloat { float f; unsigned int u; } GeFloat;
unsigned int *TexRef_WriteImageCmds(Tex *, unsigned int *, int);
unsigned int *TexRef_WriteClutCmds(Tex *, unsigned int *);
unsigned int *Model_BuildMaterialCmd(Obj *o, unsigned int *p, int idx)
{
    Mat *m = &o->model->mats[idx];
    GeFloat a;
    GeFloat b;
    *p++ = GE(0x56, m->diffuse);
    *p++ = GE(0x55, m->specular);
    *p++ = GEI(0x58, m->specular >> 24);
    *p++ = GE(0x5C, (m->diffuse >> 24 & 0xFF) << 24 | 0x9B9B9B);
    *p++ = GEI(0x5D, m->diffuse >> 24 & 0xFF);
    a.f = 0.0f;
    *p++ = GEI(0x4A, a.u >> 8);
    b.f = 0.0f;
    *p++ = GEI(0x4B, b.u >> 8);
    if (m->tex != -1) {
        p = TexRef_WriteImageCmds(&o->texs[m->tex], p, 0);
        p = TexRef_WriteClutCmds(&o->texs[m->tex], p);
        if (o->flags & 0x2000) {
            *p++ = 0xC7000101;
        } else {
            int s = 0;
            int t = 0;
            if (m->flags & 0x400)
                s = 1;
            if (m->flags & 0x800)
                t = 1;
            *p++ = 0xC7000000 | t << 8 | s;
        }
        *p++ = 0x1E000001;
    } else {
        *p++ = 0x1E000000;
    }
    return p;
}
