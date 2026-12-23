#include "game/script.h"

struct Mo { int f0; int *P() { return &f0; } char _4[0x84]; int f88; char _8[0x154]; int f1E0; };
struct Md { int f0; char _4[0xC]; Mo f10; char _1[0x4C]; int f240; char _2[0x20]; int f264; char _3[4]; int f26C, f270, f274; char _5[0x448]; int F10() { return f10.f0; } };
struct Dir { int n; char e[288][0x30]; char pad[0x208]; };
struct S { Md* f0; Script* f4; unsigned char f8; char pad9[0x4B]; int f54[8]; int f74; int f78; };
extern "C" { extern const char D_089B10FC[1]; extern const char D_089B110C[1]; extern const char D_089B1124[1]; extern const char D_089B113C[1]; extern const char D_089B1144[1]; extern const char D_089B1148[1]; extern const char D_089B1158[1]; extern const char D_089B115C[1]; extern const char D_089B1164[1]; extern const char D_089B116C[1]; extern const char D_089B1174[1]; extern const char D_089B1178[1]; extern const char D_089B118C[1]; extern const char D_089B11A4[1]; extern const char D_089B11B4[1]; extern const char D_089B11C4[1]; extern const char D_089B11D8[1]; extern const char D_089B11E8[1];
int sprintf(char *, const char *, ...); void *Mem_New(int); int func_0896B24C(int); void FieldDirectory_Ctor(Dir *); void FieldDirectory_Dtor(Dir *, int); int BgField_GetId(void); Md *BgField_GetModels(void);
void Model_InitFrom(Mo *, Mo *, int, int); void Model_CopyAnims(Mo *, Mo *); void Model_SetScale(Mo *, float); void Model_PlayMotion(Mo *, float, int, int, int, int); int FieldDirectory_Find(int, Dir *); void Path_GetDir(char *, char *); char *Path_GetExt(char *); void *memset(void *, int, unsigned); int strcmp(const char *, const char *);
void Model_Load(Mo *, char *, int, int); void Model_ShowMesh(Mo *, const char *, int); void Motion_LoadFileMode4(int *, char *); void Model_AddMotion(Mo *, int *); void UvAnimData_LoadFileMode4(int *, char *); void Model_SetUvAnim(Mo *, int *); void MaterialAnim_LoadFileMode4(int *, char *); void Model_SetMaterialAnim(Mo *, int *); void ColorAnim_LoadMode4(int *, char *); void Model_SetColorAnim(Mo *, int *);
int File_Load(char *, int, int, int, int, int); void BgField_ApplyCurrentParam(int); void FieldMap_Update(S *); void FieldMap_SaveBloom(S *); }
inline Script *NewScript() { Script *r = 0; void *p = Mem_New(0xE0); if (p) { Script_Init((Script *)p); r = (Script *)p; } return r; }
extern "C" void FieldMap_Load(S *s, int id)
{
    int idValue = id;
    char b0[0x100], b1[0x100];
    s->f78 = id;
    sprintf(b0, D_089B10FC, (s->f8 = 0, idValue));
    s->f4 = NewScript();
    if (func_0896B24C(idValue))
        sprintf(b1, D_089B110C, idValue);
    else
        sprintf(b1, D_089B1124, idValue);
    Script_LoadFile(s->f4, b1);
    s->f4->pc = Script_RunAt(s->f4, s->f4->pc);
    Dir dir;
    FieldDirectory_Ctor(&dir);
    if (BgField_GetId() == idValue) {
        Md *src = BgField_GetModels();
        for (int i = 0; i < 5; i++) {
            Md *d = &s->f0[i];
            if (d && src && (src[i].f0 & 1)) {
                d->f0 = src[i].f0;
                Model_InitFrom(&d->f10, &src[i].f10, src[i].f10.P()[0], 0);
                Model_CopyAnims(&d->f10, &src[i].f10);
                Model_SetScale(&d->f10, 0.1f);
                if (d->f10.f88)
                    Model_PlayMotion(&d->f10, 0.0f, 0, 0, 1, 0);
            }
        }
    } else if (FieldDirectory_Find(idValue, &dir)) {
        char b2[0x100];
        sprintf(b2, D_089B1124, idValue);
        Path_GetDir(b2, b1);
        int n1 = 0, n2 = 0, n3 = 0, n4 = 0, nm = 0;
        int mx = 5;
        for (int i = 0; i < dir.n; i++) {
            char *name = dir.e[i];
            char *ext = Path_GetExt(name);
            if (ext) {
                char b3[0x100];
                memset(b3, 0, 0xFF);
                sprintf(b3, D_089B113C, b1, name);
                if (!strcmp(ext, D_089B1144)) {
                    if (nm <= mx) {
                        Md *d = &s->f0[nm];
                        if (nm == 0)
                            Model_Load(&d->f10, b3, 0x12, 0);
                        else
                            Model_Load(&d->f10, b3, 2, 0);
                        if (idValue == 0xAC && i == 0)
                            Model_ShowMesh(&d->f10, D_089B1148, 0);
                        Model_SetScale(&d->f10, 0.1f);
                        d->f0 |= 1;
                        s->f54[i] = d->f10.f1E0;
                        nm++;
                    }
                } else if (!strcmp(ext, D_089B1158)) {
                    if (n2 <= mx) {
                        Md *d = &s->f0[nm - 1];
                        Motion_LoadFileMode4(&d->f26C, b3);
                        d->f270 = 0;
                        Model_AddMotion(&d->f10, &d->f26C);
                        Model_PlayMotion(&d->f10, 0.0f, 0, 0, 1, 0);
                        n2++;
                    }
                } else if (!strcmp(ext, D_089B115C)) {
                    if (n1 <= mx) {
                        Md *d = &s->f0[nm - 1];
                        UvAnimData_LoadFileMode4(&d->f240, b3);
                        Model_SetUvAnim(&d->f10, &d->f240);
                        n1++;
                    }
                } else if (!strcmp(ext, D_089B1164)) {
                    if (n3 <= mx) {
                        Md *d = &s->f0[nm - 1];
                        MaterialAnim_LoadFileMode4(&d->f274, b3);
                        Model_SetMaterialAnim(&d->f10, &d->f274);
                        n3++;
                    }
                } else if (!strcmp(ext, D_089B116C)) {
                    if (n4 <= mx) {
                        Md *d = &s->f0[nm - 1];
                        ColorAnim_LoadMode4(&d->f264, b3);
                        Model_SetColorAnim(&d->f10, &d->f264);
                        n4++;
                    }
                } else if (!strcmp(ext, D_089B1174)) {
                    s->f74 = 0;
                    s->f74 = File_Load(b3, 0, 0, -1, 0, 0);
                }
            }
        }
    }
    BgField_ApplyCurrentParam(idValue);
    if (idValue == 0x9D) {
        Md *d = &s->f0[1];
        if (d) {
            Model_ShowMesh(&d->f10, D_089B1178, 0);
            Model_ShowMesh(&d->f10, D_089B118C, 0);
            Model_ShowMesh(&d->f10, D_089B11A4, 0);
            Model_ShowMesh(&d->f10, D_089B11B4, 0);
            Model_ShowMesh(&d->f10, D_089B11C4, 0);
            Model_ShowMesh(&d->f10, D_089B11D8, 0);
            Model_ShowMesh(&d->f10, D_089B11E8, 0);
        }
    }
    if (idValue == 0x9E || idValue == 0x9F || idValue == 0xA0 || idValue == 0xA1)
        s->f0[1].f0 &= ~1;
    FieldMap_Update(s);
    FieldMap_SaveBloom(s);
    FieldDirectory_Dtor(&dir, 2);
}
