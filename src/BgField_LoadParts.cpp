#include "game/vec.h"

struct Mdl { int f0; char p[320]; unsigned char f144; };
struct Obj { Mdl *f0; char name[1164]; int f490, f494, f498; };
struct Map { Obj **objs; void *grid; void *res; };
struct Fld { int f0, f4, f8; Map *map; void *f10; void *f14; char p[416 - 24]; int f1A0; };
extern "C" { extern const char D_08A2018C[], D_08A20194[], D_08A201A8[], D_08A201B0[], D_08A201C0[], D_08A201C8[], D_08A201D8[]; int DesignData_GetModelCount(void *); void *Mem_NewArray(unsigned); char *DesignData_GetModel(void *, int); int DesignData_GetModelInstances(void *, int); short DesignData_GetModelFlags(void *, int); void Path_StripExt(const char *, char *); int sprintf(char *, const char *, ...); char *strstr(const char *, const char *); Obj *FieldModel_New(char *, int, short, unsigned, float); void Model_EnableClip(Mdl *); char *strcpy(char *, const char *); int atoi(const char *); void *__vec_new(int, int, int, void (*)(void)); void func_089A5B0C(void); void BgField_InitParts(Fld *); void BgField_UpdatePartFades(Fld *, Vec3WA *, float); }
inline void Setup(Mdl *m, int v) { m->f144 = v; m->f0 |= 0x40; }
extern "C" void BgField_LoadParts(Fld *o, const char *dir)
{
    if (!o->map) return;
    char path[128];
    char base[128];
    const char *keys[3] = { D_08A2018C, D_08A20194, D_08A201A8 };
    int n = DesignData_GetModelCount(o->map->res);
    if (!n) return;
    o->f1A0 = n;
    o->map->objs = (Obj **)Mem_NewArray(n * 4);
    Obj **objs = o->map->objs;
    for (int i = 0; i < n; i++) {
        char *nm = DesignData_GetModel(o->map->res, i);
        int cnt = DesignData_GetModelInstances(o->map->res, i);
        short fl = DesignData_GetModelFlags(o->map->res, i);
        if (cnt == 0) cnt = 1;
        if (*nm) {
            Path_StripExt(nm, base);
            sprintf(path, D_08A201B0, dir, base);
            if (strstr(nm, D_08A201C0)) {
                int add = 0;
                if (strstr(nm, D_08A201C8)) { fl |= 2; add = 2; }
                objs[i] = FieldModel_New(path, cnt, fl, 0x110, 0.1f);
                Setup((objs[i])->f0, 0x19);
                Model_EnableClip((objs[i])->f0);
                (objs[i])->f498 |= add;
                strcpy((objs[i])->name, nm);
                for (int j = 0; j < 3; j++) {
                    char *p = strstr(nm, keys[j]);
                    if (!p) continue;
                    switch (j) {
                    case 0: (objs[i])->f490 = 0; break;
                    case 1: {
                        int t = atoi(p + 17);
                        switch (t) {
                        case 0: (objs[i])->f490 = 0; break;
                        case 1: (objs[i])->f490 = 1; break;
                        case 2: (objs[i])->f490 = 2; break;
                        case 3: (objs[i])->f490 = 3; break;
                        case 4: (objs[i])->f490 = 4; break;
                        }
                        break;
                    }
                    case 2: (objs[i])->f490 = atoi(p + 5); break;
                    }
                }
            } else if (strstr(nm, D_08A201D8)) {
                objs[i] = FieldModel_New(path, cnt, fl, 0x10, 0.1f);
                Setup((objs[i])->f0, 0xFF);
                (objs[i])->f498 |= 1;
                (objs[i])->f490 = 2;
                strcpy((objs[i])->name, nm);
            } else {
                objs[i] = FieldModel_New(path, cnt, fl, 0, 0.1f);
                strcpy((objs[i])->name, nm);
            }
            Obj *b = objs[i];
            if (b) strcpy(b->name, base);
        } else {
            objs[i] = 0;
        }
    }
    if (o->f1A0) o->f10 = __vec_new(0, o->f1A0, 12, func_089A5B0C);
    o->map->grid = o->f14;
    BgField_InitParts(o);
    Vec3WA pos;
    pos.x = 0.0f; pos.y = 0.0f; pos.z = 0.0f;
    BgField_UpdatePartFades(o, &pos, 4.0f);
}