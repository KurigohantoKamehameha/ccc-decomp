#include "game/palette_list.h"
extern "C" {

struct Trip { int f0; void *a, *b; };
struct Set { void **items; int f4; void *f8; };
struct Ent { int f0; char p4[0xC]; char f10[0x230]; char f240[0x24]; char f264[8]; char f26C[8]; char f274[0xC]; char f280[0x420]; int f6A0; char p6A4[0x1C]; };
void PaletteList_Clear(PaletteList *);
void BgField_ClearParts(void *);
void Collision_Delete(void *);
void CollisionData_Free(void *);
void CollisionData_DeleteSeenFlags(void *);
void CollisionGroup_Clear(void *);
void NavGrid_Free(void *);
int DesignData_GetModelCount(void *);
void FieldModel_Delete(void *);
void Mem_FreeHeap3(void *);
void File_Free(void *);
void DesignData_Free(void *);
void ColorAnim_Unload(void *);
void Motion_Release(void *);
void MaterialAnim_Release(void *);
void UvAnimData_Release(void *);
void PaletteAnim_Clear(void *);
void Model_Unload(void *);
void Model_Reset(void *);
void Model_ClearMotions(void *);
void __vec_delete(void *, int, int, void *, int, int);
struct Dir { int n; char e[1][0x30]; char pad[0x37D8]; };
void FieldDirectory_Ctor(Dir *);
void FieldDirectory_Dtor(Dir *, int);
int FieldDirectory_Find(int, Dir *);
char *Path_GetExt(char *);
int strcmp(const char *, const char *);
char *strstr(const char *, const char *);
int BustTex_FindIdByPath(char *);
int DungeonIcon_FindIdByPath(char *);
void TexBank_Free(int);
void Sound_FreeBank(void *, int);
extern void *g_Sound;
extern const char D_08A1FE54[1], D_08A1FE24[1], D_08A1FE34[1];
}
struct F { bool b; F() : b(false) {} };
struct D2 : Dir { D2() { FieldDirectory_Ctor(this); } ~D2() { FieldDirectory_Dtor(this, 2); } };
struct Vec { int *begin, *end, *cap;
    unsigned size() const { return end - begin; }
    static void D1(int *a, int *b, const F &) { }
    static void D2(int *a, int *b, const F &, const F &) { }
    static void D0(int *a, int *b, const F &) { D1(a, b, F()); }
    static void Clr2(Vec *a, Vec *b) { int *x = a->begin, *y = b->begin; D0(x, a->end, F()); a->end = x; D0(y, b->end, F()); b->end = y; }
    static int *E(int *a, int *b) { D0(a, b, F()); return a; }
    void clear() { D2(begin, end, F(), F()); end = begin; } };
struct Obj { int f0, f4; Ent *f8; Set *fC; Trip *f10; void *f14, *f18, *f1C; char f20[0x60]; void *f80, *f84; char p88[0x18]; void *fA0; char pA4[0x6C]; PaletteList f110[5]; Vec f138, f144, f150, f15C, f168; int f174, f178, f17C, f180; char f184; char p185[0x1B]; int f1A0; };
extern "C" void BgField_Unload(Obj *o) {
    if (o->f0 == -1) return;
    for (int i = 0; i < 5; i++) PaletteList_Clear(&o->f110[i]);
    o->f174 = -1; o->f178 = -1; o->f17C = 0; o->f180 = 0; o->f184 = 0;
    BgField_ClearParts(o);
    if (o->f10) {
        for (int i = 0; i < o->f1A0; i++) {
            if (o->f10[i].b) Collision_Delete(o->f10[i].b);
            if (o->f10[i].a) CollisionData_Free(o->f10[i].a);
        }
        __vec_delete(o->f10, -1, 0xC, 0, 1, 0);
        o->f10 = 0;
    }
    if (o->f18) { CollisionData_Free(o->f18); o->f18 = 0; }
    if (o->f1C) { CollisionData_DeleteSeenFlags(o->f1C); o->f1C = 0; }
    if (o->f168.size()) {
        for (int *p = o->f168.begin, *e = o->f168.end; p != e; ++p) Sound_FreeBank(g_Sound, *p);
        o->f168.clear();
    }
    if (o->fA0) { File_Free(o->fA0); o->fA0 = 0; }
    CollisionGroup_Clear(o->f20);
    if (o->f84) { NavGrid_Free(o->f84); o->f84 = 0; }
    if (o->fC) {
        int n = DesignData_GetModelCount(o->fC->f8);
        if (n > 0 && o->fC->items) for (int i = 0; i < n; i++) FieldModel_Delete(o->fC->items[i]);
        if (o->fC->items) { Mem_FreeHeap3(o->fC->items); o->fC->items = 0; }
        File_Free(o->fC);
        o->fC = 0;
    }
    if (o->f80) { DesignData_Free(o->f80); o->f80 = 0; }
    if (o->f14) { CollisionData_Free(o->f14); o->f14 = 0; }
    { int *a = o->f138.begin, *b = o->f144.begin; o->f138.end = Vec::E(a, o->f138.end); o->f144.end = Vec::E(b, o->f144.end); }
    for (int i = 0; i < 5; i++) {
        Ent *p = &o->f8[i];
        if (p) {
            ColorAnim_Unload(p->f264); Motion_Release(p->f26C); MaterialAnim_Release(p->f274); UvAnimData_Release(p->f240); PaletteAnim_Clear(p->f280);
            Model_Unload(p->f10); Model_Reset(p->f10); Model_ClearMotions(p->f10);
            p->f6A0 = 0; p->f0 = 0;
        }
    }
    {
        D2 dir;
        if (FieldDirectory_Find(o->f0, &dir)) {
            for (int i = 0; i < dir.n; i++) {
                char *name = dir.e[i];
                char *ext = Path_GetExt(name);
                if (ext) {
                    if (!strcmp(ext, D_08A1FE54) && strstr(name, D_08A1FE24)) { int id = BustTex_FindIdByPath(name); if (id >= 0) TexBank_Free(id); }
                    else if (!strcmp(ext, D_08A1FE54) && strstr(name, D_08A1FE34)) { int id = DungeonIcon_FindIdByPath(name); if (id >= 0) TexBank_Free(id); }
                }
            }
        }
        o->f0 = -1;
        o->f4 = 0;
    }
}
