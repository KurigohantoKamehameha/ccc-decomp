#include "game/layout.h"
#include "game/state_prop.h"

struct Info {
    int a, b, c, d, e, f, g;
    bool h, i;

    Info(const Info &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g), h(o.h), i(o.i) {}

    int Index() const { return a * 2 + b; }
};

struct Ent {
    int flag;
    int image;
    int tex;
    const char *path;
    unsigned char kind;
};

struct Rec {
    int f0, f4;
    Ent *list;
    int count;
};

struct Tex {
    int id[4];
    unsigned char kind[4];
    int n, cur;
    bool f1C;

    void Next()
    {
        int k = n;
        if (++cur >= k)
            cur = 0;
        f1C = false;
    }
};

struct Surface {
    char p[0x2C];
    int image, f30, flags;
    char q[0x18];
};

struct S {
    char p[0x50];
    char l50[0x60];
    Surface sB0;
    char state[0x10];
    int f110;
    Info info;
    char q[0x70];
    Tex tex;
};

extern "C" {
extern const MethodValue Gallery_UpdateSelect_method;
extern int g_SurfaceHidden;
extern const char s_s_pak[1];
void Layout_PlayMotion(void *, int, int, int);
bool Layout_IsMotionStop(void *);
const char *Gallery_GetEntryPath(S *, int, int);
Rec *Gallery_GetEntry(S *, int, int);
void Pak_Request(const char *, int, int, int, int);
int Pak_PendingCount(void);
void Gallery_SetPhase(void *, int);
bool Flag_Get(int);
bool TexBank_Load(const char *, int, int);
void GalleryTexList_Add(Tex *, int, unsigned char);
int GalleryTexList_GetCurrent(Tex *);
void GalleryTexList_Clear(Tex *);
void Surface_SetResource(void *, int);
bool MenuInput_IsCrossPressed(int);
bool MenuInput_IsCirclePressed(int);
void Se_Play(int);
void TexBank_Free(int);
void *memset(void *, int, unsigned int);
int sprintf(char *, const char *, ...);
void Pak_Release(char *);
void Gallery_SetState(void *, const MethodValue &, bool);
}

extern "C" void Gallery_UpdateView(void *s)
{
    Info *cur = &((S *)s)->info;
    switch (((S *)s)->f110) {
    case 0:
        Layout_PlayMotion(((S *)s)->l50, 3, 1, 0);
        const char *path = Gallery_GetEntryPath((S *)s, cur->e, cur->a * 2 + cur->b);
        if (path)
            Pak_Request(path, 0, -1, 0, 0);
        Gallery_SetPhase(((S *)s)->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(((S *)s)->l50) && Pak_PendingCount() == 0) {
            Rec *r = Gallery_GetEntry((S *)s, cur->e, cur->a * 2 + cur->b);
            if (r) {
                for (int i = 0; i < r->count; i++) {
                    const char *path = r->list[i].path;
                    if (path && Flag_Get(r->list[i].flag)) {
                        int tex = r->list[i].tex;
                        if (TexBank_Load(path, tex, 0)) {
                            tex <<= 16;
                            GalleryTexList_Add(&((S *)s)->tex, tex, r->list[i].kind);
                            if (((S *)s)->sB0.image < 0) {
                                Surface_SetResource(&((S *)s)->sB0, tex);
                                ((S *)s)->sB0.flags &= ~g_SurfaceHidden;
                            }
                        }
                    }
                }
            }
            Gallery_SetPhase(((S *)s)->state, 2);
        }
        break;
    case 2:
        if (MenuInput_IsCrossPressed(1))
            Gallery_SetPhase(((S *)s)->state, 3);
        else if (MenuInput_IsCirclePressed(-1)) {
            if (((S *)s)->tex.n >= 2) {
                ((S *)s)->tex.Next();
                Se_Play(6);
                Surface_SetResource(&((S *)s)->sB0, GalleryTexList_GetCurrent(&((S *)s)->tex));
            }
        }
        break;
    case 3:
        Layout_PlayMotion(((S *)s)->l50, 6, 1, 0);
        Surface_SetResource(&((S *)s)->sB0, -1);
        ((S *)s)->sB0.flags |= g_SurfaceHidden;
        Gallery_SetPhase(((S *)s)->state, 4);
        break;
    case 4:
        if (Layout_IsMotionStop(((S *)s)->l50)) {
            int e = cur->e, idx = cur->a * 2 + cur->b;
            Rec *r = Gallery_GetEntry((S *)s, e, idx);
            if (r)
                for (int i = 0; i < r->count; i++)
                    TexBank_Free(r->list[i].tex);
            const char *path = Gallery_GetEntryPath((S *)s, e, idx);
            if (path) {
                char buf[128];
                memset(buf, 0, 128);
                sprintf(buf, s_s_pak, path);
                Pak_Release(buf);
            }
            GalleryTexList_Clear(&((S *)s)->tex);
            Gallery_SetState(((S *)s)->state, Gallery_UpdateSelect_method, false);
        }
        break;
    }
}
