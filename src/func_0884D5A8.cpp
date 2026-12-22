extern "C" {
struct Unit { int f0; char p[0x178]; int f17C; };
struct Hud { char p[0x480]; char lay[0x2A0]; int f720, f724, f728; void Show(bool on, int kind, int part); bool Neg() const { return f720 < 0; } };
struct Battle { char p[0xF4]; Unit *units[4]; char q[0x2DC]; Hud *hud; char r[0x70]; int f454; };
extern Battle *g_Battle;
extern const char D_089B1428[1], D_089B1434[1];
int func_088285D0(int, int, bool, int);
void func_0883E224(Battle *, int, int);
char *ChaData_Text0(int);
char *ChaData_Text1(int);
int strcmp(const char *, const char *);
void func_08857ABC(Hud *, char *, int);
void func_08841760(Unit *, int);
void func_08843434(Unit *, int);
void func_08856834(int *, bool, int, int);
void Layout_ShowPartNamed(void *, const char *, bool);
void Layout_SetPartNamed(void *, const char *, int);
inline void Hud::Show(bool on, int kind, int part) { func_08856834(&f720, on, kind, part); }
}
inline void Bar(Hud *h, bool k, int i, int p) { func_08856834(&h->f720, k, i, p); }
inline void Bar(Hud *h, int i, int p) { func_08856834(&h->f720, 1, i, p); }
extern "C" {
void func_0884D5A8(Battle *b)
{
    Unit **units = b->units;
    int id = func_088285D0(units[1]->f0, 10, 1, 0);
    if (id != -1) {
        func_0883E224(g_Battle, 1, id);
        int diff = 0 != strcmp(ChaData_Text0(id), ChaData_Text1(id));
        func_08857ABC(b->hud, ChaData_Text1(id), diff);
    }
    func_08841760(units[0], 0);
    Unit *u = units[0];
    u->f17C = 0;
    func_08843434(u, 4);
    u = units[1];
    u->f17C = 0;
    func_08843434(u, 4);
    Hud *hud = b->hud;
    if (hud && hud->f720 < 0) {
        int kind = b->f454;
        bool on = 1;
        func_08856834(&hud->f720, on, kind, 0x1F400C9);
        if (kind == 0) {
            Layout_ShowPartNamed(b->hud->lay, D_089B1428, 1);
            Layout_ShowPartNamed(b->hud->lay, D_089B1434, 0);
            Layout_SetPartNamed(b->hud->lay, D_089B1428, b->hud->f728);
        } else if (kind == 1) {
            Layout_ShowPartNamed(b->hud->lay, D_089B1434, 1);
            Layout_ShowPartNamed(b->hud->lay, D_089B1428, 0);
            Layout_SetPartNamed(b->hud->lay, D_089B1434, b->hud->f728);
        }
    }
}
}
