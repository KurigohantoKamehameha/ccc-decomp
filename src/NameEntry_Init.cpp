#include "game/layout.h"

extern "C" {
#include "game/name_request.h"
struct F2 { float x, y; void Set(float a, float b) { x = a; y = b; } };
struct P2 { int x, y; };
struct Ent { int a, b, id; };
struct S { char p[0x44]; void *vt; int f48[6]; char lay[0x60]; char fC0[0x130]; char f1F0[0x90]; char f280[0xC]; char f28C[0xC]; int f298, f29C, f2A0, f2A4; char seq[0x14]; NameRequest req; int pad2E8[2]; F2 f2F0; int f2F8[2]; F2 f300; int f308[2]; P2 f310, f318, f320; int f328, f32C, f330, f334, f338, f33C; unsigned char f340, f341, f342; };
extern char NameEntry_vtable[1]; extern void *g_TaskList; extern int g_PartPulse; extern const char s_select_base_add[1], NameEntry_UpdateOpen_method[1]; extern const Ent g_NameEntryTable[70]; extern const char *g_NameEntryBlankChar; extern const char g_NameEntryScrollBarPos[1];
void List_Init(void *, int); void NameEntryRes_Ctor(void *); void Layout_Init(void *); void PopupDialog_Ctor(void *); void ScrollBar_Ctor(void *); void FileBuf_Ctor(void *); void CharTable_Ctor(void *); void NameEntryState_Ctor(void *); void NameEntry_LoadAssets(S *); void List_PushBack(void *, S *); void Task_SetPriority(S *, int);
void Layout_Setup(void *, int, int, int, int, int); void Layout_SetPartFlagsNamed(void *, const char *, int); void Layout_SetPartPulseStepNamed(void *, const char *, int); void FileRef_Set(void *, int, int); void CharTable_Init(void *, int); char *Chunk_Find(void *, int); unsigned int strlen(const char *); int Table_NewRowOrFail(void *, int, int); void CharTable_Set(void *, char **, int, int); void *memcpy(void *, const void *, unsigned int);
void ScrollBar_SetupEx(void *, float, float, int, float, int, int, int); void ScrollBar_SetPos(void *, const char *); void ScrollBar_SetAdditive(void *); void NameEntry_SetState(void *, const char *, int);
}
inline int Len(char ch) { int n = 1; unsigned char c = ch; if ((c > 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0xFD)) n = 2; return n; }
enum { ONE = 1 };
enum { FAIL, OK };
extern "C" S *NameEntry_Init(S *s)
{
    List_Init(s, 0);
    s->vt = NameEntry_vtable;
    NameEntryRes_Ctor(s->f48);
    Layout_Init(s->lay);
    PopupDialog_Ctor(s->fC0);
    ScrollBar_Ctor(s->f1F0);
    FileBuf_Ctor(s->f280);
    CharTable_Ctor(s->f28C);
    s->f298 = -1;
    s->f29C = 0;
    s->f2A0 = 0;
    s->f2A4 = 0;
    NameEntryState_Ctor(s->seq);
    s->f2F0.Set(0.0f, 0.0f);
    s->f300.Set(0.0f, 0.0f);
P2 z0, z1, z2; P2 *q0 = &z0, *q1 = &z1, *q2 = &z2; { int a = 0; int b = 0; s->f310.x = a; s->f310.y = b; }
{ int a = 0; int b = 0; s->f318.x = a; s->f318.y = b; }
{ int a = 0; int b = 0; s->f320.x = a; s->f320.y = b; }
    s->f328 = 0;
    s->f32C = 0;
    s->f330 = 0;
    s->f334 = 0;
    s->f338 = 0;
    s->f33C = 0;
    s->f340 = 0;
    s->f341 = 0;
    s->f342 = 0;
    NameEntry_LoadAssets(s);
    List_PushBack(g_TaskList, s);
    Task_SetPriority(s, 7);
    Layout_Setup(s->lay, 0x401, 0x401, 0x12D, 1, 1);
    Layout_SetPartFlagsNamed(s->lay, s_select_base_add, g_PartPulse);
    Layout_SetPartPulseStepNamed(s->lay, s_select_base_add, 0x20);
    s->f2A4 = s->f48[0];
    FileRef_Set(s->f280, s->f48[1], s->f48[2]);
    CharTable_Init(s->f28C, 70);
    for (unsigned int i = 0; i < 70; i++) {
        char *text = Chunk_Find(s->f280, g_NameEntryTable[i].id);
        if (text) {
            int len = strlen(text);
            if (len >= 3) {
int k; int count = 0, used = 0; const char *p = text; while (len - used != 0) { k = Len(*p); used += k; p += k; count++; }
if (Table_NewRowOrFail(s->f28C, i, count) == 1) {
                    char *q = text;
                    for (int j = 0; j < count; j++) {
                        int k = Len(*q);
                        CharTable_Set(s->f28C, &q, i, j);
                        q += k;
                    }
                }
            }
        }
    }
    NameRequest r;
    int i;
    r.index = s->req.index;
    for (i = 0; i < 12; ++i) r.last[i] = s->req.last[i];
    for (i = 0; i < 12; ++i) r.first[i] = s->req.first[i];
    for (i = 0; i < 12; ++i) r.nick[i] = s->req.nick[i];
    r.x = s->req.x;
    r.y = s->req.y;
    for (i = 0; i < 4; i++) {
        memcpy(&r.first[i * 2], g_NameEntryBlankChar, 2);
        memcpy(&r.last[i * 2], g_NameEntryBlankChar, 2);
        memcpy(&r.nick[i * 2], g_NameEntryBlankChar, 2);
    }
    NameEntry_SetParam(s->seq, &r);
    ScrollBar_SetupEx(s->f1F0, 101.0f, 0.0f, 0xFFB2E463, 0.0f, 0xFF323800, 0, 8);
    ScrollBar_SetPos(s->f1F0, g_NameEntryScrollBarPos);
    ScrollBar_SetAdditive(s->f1F0);
    NameEntry_SetState(s->seq, NameEntry_UpdateOpen_method, 0);
    return s;
}
