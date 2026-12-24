#include "game/vec.h"
#include "game/layout.h"

struct Surface { char p[0x28]; int f28; int f2C, f30, f34, f38; char q[0x14]; };
struct Text { char p[0x40]; };
struct PartRef { const char *name; int id; };
struct S { Layout w[3]; Layout l120, l180; Surface s1E0[3]; Surface s2D0, s320, s370; Text t[3]; char f480[4]; };
extern "C" {
void Layout_Setup(Layout *, int, int, int, bool, bool);
int MainMenu_DrawCallback(int, void *);
void Layout_SetVar(Layout *, int, int (*)(int, void *));
void Layout_SetPart(Layout *, int, int);
extern const char *D_08A2933C, *D_08A29364;
void Layout_SetFlags(Layout *, const char *);
void Gauge_Setup(void *, Vec2A *, Vec2A *, const char *, int, int, float);
void Surface_SetResource(void *, int);
extern const char *const g_MainMenuGaugeImages[3];
extern int D_089BB8A8;
extern const PartRef D_089B793C[11];
void *memcpy(void *, const void *, unsigned int);
void Layout_SetPartNamed(Layout *, const char *, int);
void Layout_ShowPartNamed(Layout *, const char *, bool);
void MainMenu_InitWidgets(void *);
void FileBuf_Load(void *, const char *);
int Layout_FindPart(Layout *, const char *);
int Layout_GetPartPriorityNamed(Layout *, const char *);
void Layout_SetPartPriority(Layout *, int, int);
extern const char D_089B7994[1], D_089B79A4[1], D_089B79B4[1], D_089B79C4[1], D_089B79D4[1], D_089B79F0[1], D_089B79F8[1], D_089B7A04[1], D_089B7A10[1], D_089B7A20[1], D_089B7874[1], D_089B7864[1], D_089B7A30[1], D_089B78A0[1];
}
inline void Init(Surface *f, int id) { Surface_SetResource(f, id); f->f28 = 14; f->f38 = 1; }
extern "C" void MainMenu_SetupLayouts(S *s)
{
    Layout_Setup(&s->l120, 0x41C, 0x41C, 0x12C, 1, 1);
    Layout_SetVar(&s->l120, 0, MainMenu_DrawCallback);
    Layout_SetPart(&s->l120, 0, 0x134000B);
    Layout_SetFlags(&s->l120, D_08A2933C);
    Vec2A a, b;
    a.x = 86.0f;
    a.y = 5.0f;
    b.x = 0.0f;
    b.y = 0.0f;
    Vec2A *pb = &b;
    for (int i = 0; i < 3; i++)
        Gauge_Setup(&s->t[i], &a, pb, g_MainMenuGaugeImages[i], 1, 14, 1.0f);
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
        Layout_SetPartPriority(&s->l120, Layout_FindPart(&s->l120, n), Layout_GetPartPriorityNamed(&s->l120, n) + 1);
    }
}
