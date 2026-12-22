#ifdef __cplusplus
extern "C" {
#endif
typedef struct Clut { unsigned short mode; short pad2; int f4, f8; void *data; } Clut;
typedef struct Tex { int pad0[3]; Clut *clut; } Tex;
typedef struct Obj { int flags; int pad4[4]; Tex *tex; } Obj;
extern int D_08A29784;
extern int D_08A2978C;
extern int D_08A29810[1];
int func_088F107C(Obj *);
void *func_089966EC(int, int);
void func_088E8C98(Tex *, int, void *, void *);
void sceGuClutMode(int, int, int, int);
int func_088F1018(Obj *);
void sceGuClutLoad(int, const void *);
void sceGuBlendFunc(int, int, int, int, int);
void func_088EE444(Obj *o, int mode) {
    int *cur = &D_08A29784; int blend = mode & 0xFF00;
    if (o) {
        if (o->flags & 4) {
            if (D_08A2978C != -1) {
                void *p = func_089966EC(0x10, func_088F107C(o));
                if (p) {
                    if (o->flags & 4) func_088E8C98(o->tex, 0xFF, p, o->tex->clut->data);
                    sceGuClutMode(o->tex->clut->mode, 0, 0xFF, 0);
                    sceGuClutLoad(func_088F1018(o), p);
                }
            } else {
                sceGuClutMode(o->tex->clut->mode, 0, 0xFF, mode & 0xFF);
                sceGuClutLoad(func_088F1018(o), o->tex->clut->data);
            }
        } else if (!(o->flags & 2)) {
            if (o->flags & 1) {
                sceGuClutMode(2, 0, 0xFF, 0);
                sceGuClutLoad(1, D_08A29810);
            }
        }
    }
    if (blend != D_08A29784) {
        D_08A29784 = blend;
        switch (blend) {
        case 0x100: sceGuBlendFunc(0, 2, 10, 0, -1); break;
        case 0x200: sceGuBlendFunc(2, 2, 10, 0, -1); break;
        case 0x300: sceGuBlendFunc(1, 2, 0, 0, 0); break;
        default: sceGuBlendFunc(0, 2, 3, 0, 0); break;
        }
    }
}
#ifdef __cplusplus
}
#endif
