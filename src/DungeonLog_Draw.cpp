#ifdef __cplusplus
extern "C" {
#endif
typedef struct Part { int f00; int f04; int f08; int f0C; int f10; char pad14[0x84]; float f98; char pad9C[0x18]; float fB4; char padB8[0xCC]; int f184; char pad188[0x48]; float f1D0; float f1D4; char pad1D8[8]; } Part;
typedef struct Res { char pad00[0x88]; Part *parts; char pad8C[0x44]; int fD0; } Res;
void Text_Draw(float, float, float, float, int, int, const char *, int, unsigned int, int, unsigned int, int, int, int, int);
typedef struct GS { int f0, f4; } GS;
extern GS g_GameState;
typedef struct Mob { int f0; Res *res; } Mob;
typedef struct Talk { char p0[0x4C]; Mob *mob; char p50[0x1354]; int f13A4; int f13A8; int f13AC; int f13B0; int f13B4; int f13B8; signed char text[2][0x81]; } Talk;
void func_088E4AC0(Res *, float, float, int);
void DungeonLog_Draw(Talk *o) {
    if ((g_GameState.f4 & 0x10) && o->f13A4) {
        int i, n;
        Part *p;
        func_088E4AC0(o->mob->res, 0.0f, 0.0f, 0);
        p = o->mob->res->parts;
        p[3].f04 = -1;
        p += 3;
        n = o->f13A8 != -1 ? 1 : 2;
        for (i = 0; i < n; i++) {
            int j = i;
            if (o->f13B4 == 3) j = (o->f13B0 - i) & 1;
            if (o->text[j][0]) {
                Text_Draw(p->f1D0, p->f1D4 + (float)(i * 17) + 8.0f, p->f98, p->fB4, 0xF, 0x16, (const char *)o->text[j], 0, p->f184, p->f08, 0x200000, o->mob->res->fD0, p->f10, 0, 0);
            }
        }
    }
}
#ifdef __cplusplus
}
#endif
