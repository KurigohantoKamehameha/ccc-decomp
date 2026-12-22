struct __attribute__((aligned(16))) V { float x, y; int z, w; };
struct Mat { float m[12]; V t; };
struct Src { virtual void f0(); virtual V Get(); };
struct Node { char p[0x30]; float x, y, z; };
struct Unit { char p[0x40]; Mat f40; char q[0x124]; void *f1A4; char r[0x94]; signed char f23C, f23D; short f23E; };
struct Group { char p[0xE0]; char list[4]; };
struct Ent { char p[8]; short f8[1]; char q[0x41]; unsigned char f4B; };
struct Eff { char p[0x92]; short f92[32]; };
extern "C" {
extern Src *D_08A293D0;
void Vfpu_Mat4Identity(Mat *); void func_08943BC8(void); void func_08943B78(Eff *); Ent *func_089556BC(int); Group *func_089439E8(int);
Unit *func_0894D2C0(void *); Unit *func_0894D320(void *); void func_08998B90(Mat *, Mat *); Node *func_0894D86C(int);
void func_089482FC(void *, float, float, float); void func_08948334(void *, Node *); void func_089483A8(void *); void func_08941524(Group *);
int func_088BBBEC(Eff *e)
{
    Mat m;
    Vfpu_Mat4Identity(&m);
    if (D_08A293D0) {
        V pos = D_08A293D0->Get();
        pos.x -= 240.0f;
        pos.y -= 136.0f;
        pos.y = -pos.y;
        m.t.x = pos.x;
        m.t.y = pos.y;
    }
    func_08943BC8();
    func_08943B78(e);
    for (int i = 0; i < 32; i++) {
        Ent *ent = func_089556BC(e->f92[i]);
        if (!ent)
            continue;
        for (int j = 0; j < ent->f4B; j++) {
            Group *g = func_089439E8(ent->f8[j]);
            if (!g)
                continue;
            int n = 0;
            for (Unit *u = func_0894D2C0(g->list); u; u = func_0894D320(g->list)) {
                if (u->f23C & 2)
                    continue;
                if (u->f23D & 0x10) {
                    u->f23D |= 0x40;
                    u->f40 = m;
                }
                if (!(u->f23D & 0x40))
                    continue;
                Mat t;
                func_08998B90(&t, &u->f40);
                Node *q = func_0894D86C(u->f23E);
                if (q) {
                    q->x += t.t.x;
                    q->y += t.t.y;
                    q->z += *(float *)&t.t.z;
                    if (u->f1A4) {
                        func_089482FC(u->f1A4, q->x, q->y, q->z);
                        func_08948334(u->f1A4, q);
                        func_089483A8(u->f1A4);
                    }
                }
                n++;
            }
            if (n)
                func_08941524(g);
        }
    }
    return 1;
}
}
