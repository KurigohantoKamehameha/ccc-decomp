struct V4 { float x, y, z; int w; };
struct __attribute__((aligned(16))) A3 { float x, y, z; A3() {} A3(float a, float b, float c) { x = a; y = b; z = c; } void Set(float a, float b, float c) { x = a; y = b; z = c; } };
struct Rec { int w[10]; int f28, f2C; int r[9]; };
struct Table { char p[0x8B4]; Rec rec[1]; };
extern "C" int func_088F29CC(int, int);
struct Unit { char p[0x14]; int side; char q[0x18]; V4 f30; char r[0x12AC]; int f12EC; int Model() const { return f12EC; } int Mot(int k) { return func_088F29CC(f12EC, k); } };
struct Battle { char p[0x324]; int f324; char q[0x20]; int f348, f34C; char r[0x10]; Table *f360; int f364, f368, f36C; Unit *f370; char t[0x94]; int f408[2]; void Mark(int a, int b, int c) { f364 = a; f368 = b; f36C = c; } int Kind(int i) { int *p = f408; return p[i]; } };
struct Camera;
extern "C" {
Battle *Battle_Get(void);
extern Camera *D_08A27468;
bool func_08866618(Unit *, int);
int func_088F29CC(int, int);
void func_0884106C(Unit *, A3 *);
float func_08919B6C(const A3 *, const A3 *);
void func_0882FBE0(Camera *, int, void *);
void func_08841F10(Unit *, int, int);
void func_0882D470(Camera *, int);
void func_0882D370(Camera *, int, int);
void func_0882D320(Camera *, int);
}
struct Camera { char p[0x48]; int f48; char q[0x3F4]; int f440; char r[0x114]; float f558; int f55C; bool f560, f561; char t[0xE]; V4 f570; float f580, f584;
    void Set(int id, bool a, const V4 &pos, float ang) { func_0882FBE0(this, 12, 0); f55C = id; f558 = 0.0f; f560 = false; f561 = a; f570 = pos; f580 = ang; f584 = 1.0f; f48 |= 0x20; } };
extern "C" int func_08866B28(Unit *u, int id, int pri, int c, int d)
{
    Battle *b = Battle_Get();
    if (b) {
        int k = b->Kind(b->f324);
        if ((k == 0xB || k == 0xC) && ((k == 0xB && u->side == 0) || (k == 0xC && u->side == 1)))
            return 0;
    }
    int cur = D_08A27468->f440;
    int r = func_08866618(u, c);
    if (cur == -1 || cur >= pri) {
        if (r) {
            D_08A27468->f440 = pri;
            if (d) {
                A3 dir;
                A3 v(0.0f, 0.0f, 1.0f);
                Camera *cam = D_08A27468;
                int n = func_088F29CC(u->f12EC, id);
                func_0884106C(u, &dir);
                cam->Set(n, false, u->f30, func_08919B6C(&v, &dir));
                if (u->side >= 2)
                    func_08841F10(u, 0, 0);
            } else {
                Battle *q = Battle_Get();
                if (q) {
                    if (id != -1) {
                        Rec rec = q->f360->rec[id];
                        if (rec.f28 > 0) {
                            q->f34C = rec.f28;
                            q->f348 |= 1;
                            int t = rec.f2C;
                            int sd = u->side;
                            q->f364 = t;
                            q->f368 = id;
                            q->f36C = sd;
                        } else {
                            q->f370 = u;
                            if (id >= 0) {
                                func_0882FBE0(D_08A27468, 7, 0);
                                func_0882D470(D_08A27468, id);
                            } else {
                                func_0882FBE0(D_08A27468, 2, 0);
                                func_0882D370(D_08A27468, 1, 1);
                                func_0882D320(D_08A27468, 3);
                            }
                        }
                    } else {
                        func_0882FBE0(D_08A27468, 2, 0);
                        func_0882D370(D_08A27468, 1, 1);
                        func_0882D320(D_08A27468, 3);
                    }
                }
            }
        }
    }
    return r;
}
