extern "C" {

typedef struct __attribute__((aligned(16))) {
    float m[4][4];
} Mat4;
typedef struct __attribute__((aligned(16))) {
    float x, y, z, w;
} Vec4;
typedef struct {
    char pad00[0x14];
    void *f14;
} Sub4C;
typedef struct {
    char pad00[0x4C];
    Sub4C *f4C;
    char pad50[0x120];
    float f170;
    float f174;
    float f178;
    char pad17C[0x18];
    float f194;
    char pad198[0x44];
    void *f1DC;
    void *f1E0;
} Actor;
typedef struct {
    Actor *f00;
    void *f04;
    void *f08;
} Slot;
typedef struct {
    char pad00[0x10];
    Slot *f10;
    char pad14[0x6C];
    void *f80;
    char pad84[0x11C];
    int f1A0;
} Mgr;
typedef struct {
    char pad00[0x1C];
    int f1C;
} GameState;
extern const char *D_08A2B584[0x1A];
extern GameState g_GameState;
extern char D_08A1FFC8[1];
extern char D_08A1FFD8[1];
extern void *memcpy(void *, const void *, unsigned int);
extern const char *func_088F5A88(void *, int);
extern char *strstr(const char *, const char *);
extern int sprintf(char *, const char *, ...);
extern void Path_StripExt(const char *, char *);
extern void *func_088F5D04(const char *, int);
extern void Vfpu_Mat4Identity(Mat4 *);
extern void sceVfpuMatrix4RotY(Mat4 *, Mat4 *, float);
extern void func_08998CAC(Mat4 *, Mat4 *, Vec4 *);
extern void *func_08966004(void *, int, Mat4 *);
void Field_LoadFld(Mgr *s, Actor *a, int id) {
    const char *tbl[0x1A];
    char buf0[0x100];
    char buf1[0x100];
    char buf2[0x100];
    Mat4 m;
    Vec4 pos;
    const char *name;
    char *hit;
    int idx;
    if (!a) {
        return;
    }
    memcpy(tbl, D_08A2B584, sizeof(tbl));
    name = func_088F5A88(s->f80, id);
    for (int i = 0; i < 0x1A; i++) {
        hit = strstr(name, tbl[i]);
        if (hit) {
            goto found;
        }
    }
    return;
found:
    idx = -1;
    sprintf(buf1, D_08A1FFC8, g_GameState.f1C);
    Path_StripExt(hit, buf2);
    sprintf(buf0, D_08A1FFD8, buf1, buf2);
    for (int i = 0; i < s->f1A0; i++) {
        if (!s->f10[i].f04) {
            s->f10[i].f04 = func_088F5D04(buf0, 0);
            a->f1DC = s->f10[i].f04;
            s->f10[i].f00 = a;
            idx = i;
            break;
        }
    }
    if (idx < 0 || idx >= s->f1A0) {
        return;
    }
    Vfpu_Mat4Identity(&m);
    sceVfpuMatrix4RotY(&m, &m, a->f194);
    pos.x = a->f170;
    pos.y = a->f174;
    pos.z = a->f178;
    pos.w = 1.0f;
    func_08998CAC(&m, &m, &pos);
    if (a->f1DC) {
        a->f1E0 = func_08966004(a->f1DC, 0, &m);
        s->f10[idx].f08 = func_08966004(a->f1DC, 0, &m);
        a->f4C->f14 = s->f10[idx].f08;
    }
}

}
