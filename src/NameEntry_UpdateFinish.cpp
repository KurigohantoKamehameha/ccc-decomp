#include "game/save.h"
#include "game/layout.h"
extern "C" {
#include "game/name_request.h"
}
extern "C" {
extern int g_LayoutHidden;
void Layout_PlayMotion(void *, int, unsigned char, unsigned char); int Layout_IsMotionStop(void *); void Layout_SetFlags(void *, int); void NameEntry_SetPhase(void *, int);
int strlen(const char *); void Save_SetPlayer(int); int CharaParam_FindIndex(int); int MasterParam_Copy(void *, int);
}
struct Names { char a[12], b[12], c[12]; };
struct H { void *p; H() {} H(Layout *q) : p(q) {} };
struct S { char p[0x60]; Layout lay; char padC0[0x1E8]; char seq[0x10]; int state; NameRequest req; };
inline void Trim(char *s)
{
    int i = strlen(s) - 2;
    while (i >= 0) {
        if (memcmp(s + i, g_NameEntryBlankChar, 2) != 0) break;
        s[i] = 0;
        s[i + 1] = 0;
        i -= 2;
    }
}
#define TRIM(s) for (int i = strlen(s) - 2; i >= 0; i -= 2) { if (memcmp(&s[i], g_NameEntryBlankChar, 2) != 0) break; s[i] = 0; s[i + 1] = 0; }
extern "C" void NameEntry_UpdateFinish(S *s)
{
    NameRequest r;
    switch (s->state) {
    case 0:
        Layout_PlayMotion(&s->lay, 6, 0, 0);
        NameEntry_SetPhase(s->seq, 1);
        break;
    case 1:
        H l;
        l.p = &s->lay;
        int e = Layout_IsMotionStop(l.p);
        Layout *q = (Layout *)l.p;
        if (e == 1) {
            Layout_SetFlags(q, g_LayoutHidden);
            NameEntry_SetPhase(s->seq, 2);
        }
        break;
    case 2:
        r = s->req;
        r.y = 1;
        NameEntry_SetParam(s->seq, &r);
        Save *sv = &g_Save;
        Names *nm = (Names *)sv->familyName;
        Save_SetPlayer(r.index);
        TRIM(r.first) TRIM(r.last) TRIM(r.nick) memcpy(nm->a, r.first, 12);
        memcpy(nm->b, r.last, 12);
        memcpy(nm->c, r.nick, 12);
        int idx = r.index != 0;
        sv->f8 = idx;
        switch (idx) {
        case 0:
            sv->f10 = 0;
            sv->f14 = 0;
            sv->f18 = 0;
            sv->f1C = 0;
            sv->f1E = 0;
            break;
        case 1:
            sv->f10 = 1;
            sv->f14 = 1;
            sv->f18 = 1;
            sv->f1C = 0;
            sv->f1E = 0;
            break;
        }
        int t = CharaParam_FindIndex(idx);
        MasterParam_Copy(&sv->fCC4, t);
        break;
    }
}
