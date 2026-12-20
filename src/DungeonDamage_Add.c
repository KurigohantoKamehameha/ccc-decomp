struct Slot {
    void *f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
    int f1C;
    float f20;
    float f24;
    int f28;
    int f2C;
};
struct Obj { char pad[0x50]; struct Slot slots[5]; };
struct Cam { char pad[0x50]; char f50[4]; };
struct V4 { float x, y, z, w; };
extern struct Cam *D_08A27468;
void Mob_Play(void *, int, int, int);
void func_088F3328(void *, struct V4 *, void *);
int DungeonDamage_Add(struct Obj *o, void *p1, int p2, int p3, int p4, int p5) {
    int i;
    for (i = 0; i < 5; i++) {
        if (!(o->slots[i].f4 & 1)) {
            void *cam = D_08A27468->f50;
            struct V4 v;
            if (p2 < 0) {
                Mob_Play(o->slots[i].f0, -1, 0, 0);
            } else {
                Mob_Play(o->slots[i].f0, -1, 1, 0);
            }
            func_088F3328(cam, &v, p1);
            o->slots[i].f8 = p2;
            o->slots[i].f20 = v.x;
            o->slots[i].f24 = v.y;
            o->slots[i].fC = p3;
            o->slots[i].f4 = 1;
            o->slots[i].f10 = p4;
            if (p4 == 0) {
                o->slots[i].f4 |= 2;
            }
            if (p5 != 0) {
                o->slots[i].f4 |= 4;
            }
            return 1;
        }
    }
    return 0;
}
