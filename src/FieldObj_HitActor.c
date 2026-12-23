typedef struct A A;
struct A { char p0[0xC]; int fC, f10, f14, f18, f1C; char p20[0x20]; int f40, f44; char p48[4]; int f4C; char p50[0x84]; int fD4; char pD8[0xC]; int fE4; char pE8[0x3CC - 0xE8]; int f3CC; char p3D0[0x930 - 0x3D0]; A *f930, *f934; char p938[0x10]; int *f948; char p94C[0x44]; char name[0x90]; char dmg[0x10]; };
typedef struct S8 { char p[0x18]; int f18; } S8;
typedef struct B { char p0[0xEC]; int fEC; char pF0[8]; int fF8, fFC; char p100[0xC]; int f10C, f110; char p114[8]; int f11C; char p120[0x50]; char s170[0x48]; A *f1B8; } B;
extern const char D_089BDBCC[1]; extern int D_08A27468;
int func_0880B988(A *, int); void func_0880B9B4(A *, int); int func_08821E64(int); char *strstr(const char *, const char *); int func_0882171C(A *, int); int func_0880AB64(A *, int, int, int); void DungeonDamage_Show(void *, int, int, int, int); int func_0882AD94(A *); void func_088273F0(A *, float); void func_08826EBC(A *, float); int Chara_GetHp(A *); int Chara_GetMaxHp(A *); void FieldTrap_ShowBlast(A *); void Actor_SwapWithPartner(void *, void *, A *); void FieldTrap_ShowHit(A *); void func_08817E04(int, int, int); void func_0882DED4(int, float, int, int, float, float, float, float, float); A *Actor_FindByKind(int); int func_08829600(A *); void func_088178F0(A *, int, int); int FieldStatus_GetFlags(void); void FieldTrap_SpawnStan(A *); int func_08826B4C(A *); void func_08826D0C(A *, int);
void FieldObj_HitActor(B *b, A *a);
void FieldObj_HitActor(B *b, A *a)
{
    int st = 0, fl = 0;
    if (a->f1C & 0x10000) return;
    if (func_0880B988(a, b->fF8)) return;
    if (a->fC && !func_08821E64(a->f14)) return;
    if (strstr(a->name, D_089BDBCC)) return;
    if ((b->fEC & 0x400000) && a->f18) return;
    if (!(b->fEC & 0x4000000)) {
        if (!func_0882171C(a, 1)) return;
        if (a->f14 == 0x72) return;
    }
    if (b->f10C != -1) {
        int d = func_0880AB64(a, b->f10C, b->f110, b->f11C);
        DungeonDamage_Show(a->dmg, d, -1, 0, 0);
        if ((a->f1C & 0x4000) && a->f934) { d = func_0880AB64(a->f934, b->f10C, b->f110, b->f11C); DungeonDamage_Show(a->f934->dmg, d, -1, 0, 0); }
    }
    switch (b->f10C) {
        case -1:
        if (b->f1B8) {
            if (!func_0882AD94(a)) {
                if (!a->fC) {
                    func_088273F0(a, -0.13f);
                    DungeonDamage_Show(a->dmg, (int)(Chara_GetHp(a) * -0.13f), -1, 0, 0);
                    if (a->f934) {
                        func_08826EBC(a->f934, -0.13f);
                        DungeonDamage_Show(a->f934->dmg, (int)(Chara_GetMaxHp(a->f934) * -0.13f), -1, 0, 0);
                        func_088273F0(a->f934, -0.13f);
                    }
                }
                FieldTrap_ShowBlast(a);
                st = 9;
                fl = 0x20;
            } else {
                Actor_SwapWithPartner(b->s170, b->f1B8->dmg, a);
                FieldTrap_ShowHit(a);
                fl = 0x8000;
            }
            func_08817E04(0, 0xF, 0);
        }
        break;
        case 0x1D:
        st = 1;
        fl = 0x20;
        switch (b->fFC) {
            case 0: st = 0x11; break;
            case 1: st = 0x21; break;
        }
        a->f3CC -= 2;
        break;
    }
    if (fl) {
        if (!(fl & 0x8000)) {
            if (a->f1C & 0x14000) {
                a->fD4 = 0x96;
                if ((a->f1C & 0x4000) && a->f934) a->f934->fD4 = 0x96;
            }
            if (a->f40 & 0x30000) {
                if (a->f1C & 0x10000) {
                    if (a->f930) a->f930->f4C |= 0x200;
                } else {
                    a->f4C |= 0x200;
                }
            }
        }
        if (b->fEC & 0x400000) {
            func_0882DED4(D_08A27468, 0.0f, 4, 0x1E, 1.25f, 0.75f, 0.75f, 100.0f, 100.0f);
        } else if (a->fC) {
            A *p = Actor_FindByKind(0);
            if (p) {
                if (func_08829600(p) - func_08829600(a) >= 5) {
                    if (!(*a->f948 & 0x8000)) {
                        a->f1C |= 0x80;
                        func_088178F0(a, 0x11, 0);
                    }
                    goto end;
                } else if (b->f1B8 && !b->f1B8->f18 && (FieldStatus_GetFlags() & 0x80)) {
                    a->fE4 = 0xE1;
                    st |= 0x40;
                    FieldTrap_SpawnStan(a);
                } else {
                    a->fE4 = 0x96;
                    FieldTrap_SpawnStan(a);
                }
                if ((a->f1C & 0x4000) && a->f934) { a->f934->fE4 = a->fE4; FieldTrap_SpawnStan(a->f934); }
            }
        }
        end:
        a->f40 |= fl;
        a->f44 = st;
        if ((a->f1C & 0x4000) && a->f934) {
            a->f934->f40 |= fl;
            a->f934->f44 = st;
        }
        if ((a->f1C & 0x4000) && a->f934 && func_08826B4C(a->f934) <= 0) func_08826D0C(a->f934, 1);
    }
    if (b->fEC & 0x4000000) a->f4C |= 0x80;
    else if (b->fEC & 0x400000) a->f4C |= 0x40;
    b->fEC |= 0x200;
    func_0880B9B4(a, b->fF8);
}
