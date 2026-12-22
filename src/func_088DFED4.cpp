struct __attribute__((aligned(16))) Mat { float m[4][4]; };
struct P3 { float x, y, z; };
struct Eff { char p[0x108]; P3 pos; };
struct Obj { char p[0x54]; int state; char q[0x88]; int kind; char r[0x84]; void *model; char s[8]; float y; };
extern "C" { int func_08968354(int); void Vfpu_Mat4Identity(Mat *); void func_088FCBF0(void *, int, Mat *); Eff *func_089566C4(int, int); }
extern "C" void func_088DFED4(Obj *o)
{
    Mat m;
    void *mdl = o->model;
    int ids[3] = { 5, 6, 7 };
    int one[1] = { 9 };
    P3 a, b;
    int id, n;
    int *p;
    if (mdl && !func_08968354(0x100)) {
        Vfpu_Mat4Identity(&m);
        switch (o->kind) {
        case 0x17:
            id = 0x222600B;
            func_088FCBF0(mdl, 4, &m);
            p = ids;
            n = 3;
            break;
        case 0x18:
            id = 0x222600C;
            func_088FCBF0(mdl, 9, &m);
            p = one;
            n = 1;
            break;
        default:
            return;
        }
        switch (o->state) {
        case 0:
            if (m.m[3][1] - o->y > 0.0f) {
                o->state = 1;
                if (o->kind == 0x18) {
                    for (int i = 0; i < n; i++) {
                Eff *e = func_089566C4(id, 1);
                if (e) {
                    func_088FCBF0(mdl, p[i], &m);
                    a.x = m.m[3][0];
                    a.y = o->y;
                    a.z = m.m[3][2];
                    e->pos = a;
                }
            }
                }
            }
            break;
        case 1:
            if (m.m[3][1] - o->y < 0.0f) {
                o->state = 0;
                for (int i = 0; i < n; i++) {
                Eff *e = func_089566C4(id, 1);
                if (e) {
                    func_088FCBF0(mdl, p[i], &m);
                    b.x = m.m[3][0];
                    b.y = o->y;
                    b.z = m.m[3][2];
                    e->pos = b;
                }
            }
            }
            break;
        }
    }
}
