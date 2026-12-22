struct Layout { char p[0x60]; };
struct __attribute__((aligned(16))) P2 { float x, y; };
struct Surface { char p[0x28]; int f28; int f2C, f30, f34, f38; char q[0x14]; };
struct Text { char p[0x40]; };
struct PartRef { const char *name; int id; };
struct S { Layout w[3]; Layout l120, l180; Surface s1E0[3]; Surface s2D0, s320, s370; Text t[3]; char f480[4]; };
extern "C" {
void Layout_Setup(void *, int, int, int, bool, bool);
int func_08889D80(int, void *);
void func_088B6AA4(void *, int, int (*)(int, void *));
void Layout_SetPart(void *, int, int);
extern const char *D_08A2933C, *D_08A29364;
void Layout_SetFlags(void *, const char *);
void func_08878D84(void *, P2 *, P2 *, const char *, int, int, float);
void Surface_SetResource(void *, int);
extern const char *const D_089B7884[3];
extern int D_089BB8A8;
extern const PartRef D_089B793C[11];
void *memcpy(void *, const void *, unsigned int);
void Layout_SetPartNamed(void *, const char *, int);
void Layout_ShowPartNamed(void *, const char *, bool);
void MainMenu_InitWidgets(void *);
void FileBuf_Load(void *, const char *);
int Layout_FindPart(void *, const char *);
int func_088B81C8(void *, const char *);
void func_088B8108(void *, int, int);
extern const char D_089B7994[1], D_089B79A4[1], D_089B79B4[1], D_089B79C4[1], D_089B79D4[1], D_089B79F0[1], D_089B79F8[1], D_089B7A04[1], D_089B7A10[1], D_089B7A20[1], D_089B7874[1], D_089B7864[1], D_089B7A30[1], D_089B78A0[1];
}
inline void Init(Surface *f, int id) { Surface_SetResource(f, id); f->f28 = 14; f->f38 = 1; }
extern "C" void func_0888A1C8(S *s)
{
    Layout_Setup(&s->l120, 0x41C, 0x41C, 0x12C, 1, 1);
    func_088B6AA4(&s->l120, 0, func_08889D80);
    Layout_SetPart(&s->l120, 0, 0x134000B);
    Layout_SetFlags(&s->l120, D_08A2933C);
    P2 a, b;
    a.x = 86.0f;
    a.y = 5.0f;
    b.x = 0.0f;
    b.y = 0.0f;
    P2 *pb = &b;
    for (int i = 0; i < 3; i++)
        func_08878D84(&s->t[i], &a, pb, D_089B7884[i], 1, 14, 1.0f);
    Layout_Setup(&s->l180, 0x41D, 0x41D, 0x12C, 1, 1);
    Init(&s->s2D0, -1);
    Init(&s->s320, -1);
    Init(&s->s370, -1);
    s->s370.f34 |= D_089BB8A8;
    for (int i = 0; i < 3; i++)
        Init(&s->s1E0[i], 0x1340020);
    PartRef parts[11];
    memcpy(parts, D_089B793C, sizeof(parts));
    for (unsigned int i = 0; i < 11; i++)
        Layout_SetPartNamed(&s->l120, parts[i].name, parts[i].id);
    const char *hide[4] = { D_089B7994, D_089B79A4, D_089B79B4, D_089B79C4 };
    for (unsigned int i = 0; i < 4; i++)
        Layout_ShowPartNamed(&s->l120, hide[i], false);
    Layout_SetFlags(&s->l120, D_08A29364);
    MainMenu_InitWidgets(s);
    FileBuf_Load(s->f480, D_089B79D4);
    const char *names[10] = { D_089B79F0, D_089B79F8, D_089B7A04, D_089B7A10, D_089B7A20, D_089B7874, D_089B7864, D_089B7A30, D_089B7994, D_089B78A0 };
    for (unsigned int i = 0; i < 10; i++) {
        const char *n = names[i];
        func_088B8108(&s->l120, Layout_FindPart(&s->l120, n), func_088B81C8(&s->l120, n) + 1);
    }
}
