struct __attribute__((aligned(16))) Vec4 {
    float x, y, z;
    int w;
};
struct GlobalA {
    char pad0[0x330];
    float f330;
    float f334;
    float f338;
    char pad1[0x3BC - 0x33C];
    int f3BC;
};
struct Ent {
    void *f0;
    char pad[0x498 - 4];
    int f498;
};
struct SubC {
    struct Ent **f0;
    int f4;
    void *f8;
};
struct Obj {
    int f0;
    int f4;
    int f8;
    struct SubC *fC;
};
struct GameState {
    int f0;
    int f4;
};
extern struct GlobalA *D_08A27468;
extern struct GameState g_GameState;
void *Actor_FindByKind(int);
void Actor_GetPos(void *, struct Vec4 *);
void func_08963A2C(struct Obj *, struct Vec4 *, float);
int func_088F5A40(void *);
void func_088FBE50(void *);
void func_08965FD8(void);
void func_0896081C(struct Obj *);
void func_08960BD8(struct Obj *);
void func_0895FC54(struct Obj *);
void func_089650B4(struct Obj *);
void func_0895E66C(struct Obj *s) {
    if (s->fC) {
        struct Vec4 pos;
        void *act = Actor_FindByKind(D_08A27468->f3BC);
        int n, i;
        if (act) {
            Actor_GetPos(act, &pos);
        } else {
            struct Vec4 tmp;
            struct Vec4 *pt = &tmp;
            tmp.x = D_08A27468->f330;
            tmp.y = D_08A27468->f334;
            tmp.z = D_08A27468->f338;
            pos = tmp;
        }
        func_08963A2C(s, &pos, 4.0f);
        n = func_088F5A40(s->fC->f8);
        for (i = 0; i < n; i++) {
            struct Ent *e = s->fC->f0[i];
            if (e && (e->f498 & 2)) {
                func_088FBE50(e->f0);
            }
        }
    }
    func_08965FD8();
    if (s->f4 & 1) {
        if (g_GameState.f4 & 0x40) {
            func_0896081C(s);
        } else {
            func_08960BD8(s);
        }
    } else {
        func_08960BD8(s);
    }
    func_0895FC54(s);
    func_089650B4(s);
}
