extern "C" {

struct GameState { int f0; unsigned int flags; };
struct V3 { float x, y, z; };
struct Mdl {
    char pad0[0x10];
    V3 pos;
    char pad1[0x24 - 0x1C];
    float rotY;
    void setPos(const float *p) {
        if (p) {
            pos.x = p[0];
            pos.y = p[1];
            pos.z = p[2];
        }
    }
    void setRotY(float r) { rotY = r; }
};
struct Holder { Mdl *mdl; };
struct Entry {
    Holder *holder;
    int f4;
    unsigned int flags;
    float alpha;
    float rotY;
    char pad[0x20 - 0x14];
    V3 pos;
    int f2C;
};
struct Obj { int f0; unsigned int flags; int f8; int fC; };
extern GameState g_GameState;
int func_08996A84(void);
void sceGuBlendFunc(int, int, int, int, int);
void sceGuDisable(int, int);
void sceGuDepthMask(int);
void sceGuTexFilter(int, int);
void sceGuTexOffset(float, float);
void sceGuTexWrap(int, int);
void func_089065A4(void);
Entry *func_08960CF0(Obj *);
Entry *func_08960D20(Obj *);
void sceGuAmbient(unsigned int);
void func_08901714(Mdl *);
void sceGuSetAllStatus(int);
static inline unsigned int MakeColor(unsigned char a) {
    return ((unsigned int)a << 24) | 0x9B9B9B;
}
void func_0895EC64(Obj *o) {
    if (!(g_GameState.flags & 0x40)) return;
    if (o->flags & 2) return;
    if (!o->fC) return;
    int st = func_08996A84();
    sceGuBlendFunc(0, 2, 10, 0, -1);
    sceGuDisable(5, 0);
    sceGuDisable(1, 1);
    sceGuDisable(9, 1);
    sceGuDisable(7, 0);
    sceGuDepthMask(1);
    sceGuTexFilter(1, 1);
    sceGuTexOffset(0.0f, 0.0f);
    sceGuTexWrap(0, 0);
    sceGuDisable(0x15, 1);
    func_089065A4();
    Entry *it = func_08960CF0(o);
    Entry *end = func_08960D20(o);
    while (it != end) {
        if (it) {
            Holder *h = it->holder;
            if (h) {
                if ((it->flags & 0x2000) || (it->flags & 0x10000)) { it++; continue; }
                h->mdl->setPos(&it->pos.x);
                h->mdl->setRotY(it->rotY);
                if (it->alpha < 1.0f) { it++; continue; }
                sceGuAmbient(MakeColor((unsigned char)(it->alpha * 255.0f)));
                func_08901714(h->mdl);
            }
        }
        it++;
    }
    sceGuSetAllStatus(st);
    sceGuBlendFunc(0, 2, 3, 0, 0);
    sceGuDepthMask(0);
}

}
