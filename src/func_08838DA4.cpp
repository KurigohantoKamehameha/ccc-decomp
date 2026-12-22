extern "C" {
struct Battle;
struct Hud;
extern Battle *g_Battle;
void func_0883E224(Battle *, bool, int);
const char *ChaData_Text0(int);
const char *ChaData_Text1(int);
int strcmp(const char *, const char *);
void func_08857ABC(Hud *, const char *, int);
struct Unit { int f0; char p[0x178]; int f17C; };
void func_08841760(Unit *, int);
void func_08843434(Unit *, int);
void func_0884DC30(Battle *, int);
void func_08856834(void *, int, int, int);
void Layout_ShowPartNamed(void *, const char *, bool);
void Layout_SetPartNamed(void *, const char *, int);
extern const char D_089B08C8[1], D_089B08D4[1];
}
struct Slot { int a, b, c, d, e; };
struct Gauge { int f0, f4, f8; };
struct Hud { char p[0x480]; char lay[0x2A0]; Gauge g; char q[0x160]; int f88C, f890, f894; Slot slots[2];
    void Go(int k, int side, int res) { func_08856834(&g, k, side, res); } void Turn(int n) { f88C = n; f890 = 0; f894 = 0; }
    int D(int i) { return slots[i].d; }
    int A(int i) { return slots[i].a; }
    Slot (*All())[2] { return &slots; }
    Slot *At(int i) { Slot *s = slots; s += i; return s; }
    bool Busy(int i) { return slots[i].d != -1 && slots[i].a != -1; }
    void Set(int i) { slots[i].b = -1; slots[i].c = 0; slots[i].d = 2; }
    void Show(int side, int res) { if (side != -1 && res != -1) { func_08856834(&g, 4, side, res);
        if (side == 0) { Layout_ShowPartNamed(lay, D_089B08C8, 1); } } } };
struct Battle { char p[0xF4]; Unit *units[4]; char q0[0xD0]; int f1D4, f1D8; char q1[0x104]; int f2E0, f2E4; char q2[0x3C]; int f324, f328, f32C; char q3[0x18]; int f348; char q4[0x38]; int f384; char q5[0x58]; Hud *hud; bool Has(int f) { return (f32C & f) != 0; } };
inline void Learn(Battle *b, int id, bool on)
{
    if (id != -1) {
        func_0883E224(g_Battle, on, id);
        int diff = strcmp(ChaData_Text0(id), ChaData_Text1(id)) != 0;
        Hud *h = b->hud;
        func_08857ABC(h, ChaData_Text1(id), diff);
        for (int i = 0; i < 2; i++) {
            if (b->hud->At(i)->d != -1 && b->hud->At(i)->a != -1) b->hud->Set(i);
        }
    }
}
extern "C" void func_08838DA4(Battle *b)
{
    int id = 0x161;
    Learn(b, id, 1);
    Unit **units = b->units;
    func_08841760(units[0], 0);
    Unit *u = units[1];
    u->f17C = 0;
    func_08843434(u, 4);
    func_0884DC30(b, 0);
    b->f384 = 0;
    b->f1D8 = 0;
    b->f1D4 = 0;
    b->f2E4 = 0;
    b->f2E0 = 0;
    if (b->f324 == 0)
        b->hud->Turn(1);
    else
        b->hud->Turn(b->f324 + 1);
    b->f348 |= 4;
    Hud *hud = b->hud;
    if (hud && hud->g.f0 < 0) {
        int side = -1;
        int res = -1;
        if (b->Has(0x100)) {
            side = 1;
            res = 0x1F400C8;
        }
        if (side != -1 && res != -1) {
            int k = 4;
            func_08856834(&hud->g, k, side, res);
            if (side == 0) {
                Layout_ShowPartNamed(b->hud->lay, D_089B08C8, 1);
                Layout_ShowPartNamed(b->hud->lay, D_089B08D4, 0);
                Layout_SetPartNamed(b->hud->lay, D_089B08C8, b->hud->g.f8);
            } else if (side == 1) {
                Layout_ShowPartNamed(b->hud->lay, D_089B08D4, 1);
                Layout_ShowPartNamed(b->hud->lay, D_089B08C8, 0);
                Layout_SetPartNamed(b->hud->lay, D_089B08D4, b->hud->g.f8);
            }
        }
    }
}
