#include "game/layout.h"

typedef struct { char p[0x180]; Layout layout; } Screen;
extern const char D_089B173C[1], D_089B175C[1];
extern int g_ResultPartNames[36], g_ResultParts[36];
extern void TexBank_Load(const char *, int, int);
extern void LayoutRes_Load(const char *, int, int);
extern void Layout_Setup(Layout *, int, int, int, int, int);
extern int Layout_FindPartIndex(Layout *, int);
extern void Layout_ShowPartNamed(Layout *, int, unsigned char);
extern void Layout_SetPart(Layout *, int, int);
extern void Layout_ShowPart(Layout *, int, int);
extern void Layout_PlayMotion(Layout *, int, int, int);
extern void Layout_Update(Layout *);
void BattleHud_LoadResult(Screen *s)
{
    TexBank_Load(D_089B173C, 0x1F5, 0);
    LayoutRes_Load(D_089B175C, 0x7D4, 1);
    Layout_Setup(&s->layout, 0x7D4, 0x7D0, 0x1F5, 1, 1);
    int i;
    for (i = 0; i < 36; i++) g_ResultParts[i] = Layout_FindPartIndex(&s->layout, g_ResultPartNames[i]);
    Layout_ShowPartNamed(&s->layout, g_ResultPartNames[18], 0);
    Layout_SetPart(&s->layout, 0, 0x134000B);
    Layout_SetPart(&s->layout, 0x3C, 0x1340042);
    Layout_SetPart(&s->layout, 0x3D, 0x1340042);
    Layout_ShowPart(&s->layout, 0x39, 0);
    Layout_PlayMotion(&s->layout, 0xE, 1, 0);
    Layout_Update(&s->layout);
}
