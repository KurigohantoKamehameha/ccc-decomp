#include "game/script.h"

struct Mo {
    int f0;

    int *P() { return &f0; }

    char _4[0x84];
    int f88;
    char _8[0x154];
    int f1E0;
};

struct Md {
    int f0;
    char _4[0xC];
    Mo f10;
    char _1[0x4C];
    int f240;
    char _2[0x20];
    int f264;
    char _3[4];
    int f26C, f270, f274;
    char _5[0x448];

    int F10() { return f10.f0; }
};

struct Dir {
    int n;
    char e[288][0x30];
    char pad[0x208];
};

struct S {
    Md *f0;
    Script *f4;
    unsigned char hideEffects;
    char pad9[0x4B];
    int modelColors[8];
    int extraFile;
    int mapId;
};

extern "C" {
extern const char s_field_new_03d[1];
extern const char s_field_new_03d_1000_dat[1];
extern const char s_field_new_03d_0000_dat[1];
extern const char s_fmt_s_s[1];
extern const char s_Im[1];
extern const char s_floor00Shape[1];
extern const char s_Imm[1];
extern const char s_Imta[1];
extern const char s_Impt[1];
extern const char s_Imma[1];
extern const char s_bin[1];
extern const char s_ev_hasu_waterShape[1];
extern const char s_ev_hasu_under10Shape[1];
extern const char s_ev_water_AShape[1];
extern const char s_ev_water_BShape[1];
extern const char s_ev_hasu_bg01Shape[1];
extern const char s_ev_hasuShape[1];
extern const char s_ev_hasu_lightShape[1];
int sprintf(char *, const char *, ...);
void *Mem_New(int);
int Area_UsesDungeonPaks(int);
void FieldDirectory_Ctor(Dir *);
void FieldDirectory_Dtor(Dir *, int);
int BgField_GetId(void);
Md *BgField_GetModels(void);
void Model_InitFrom(Mo *, Mo *, int, int);
void Model_CopyAnims(Mo *, Mo *);
void Model_SetScale(Mo *, float);
void Model_PlayMotion(Mo *, float, int, int, int, int);
int FieldDirectory_Find(int, Dir *);
void Path_GetDir(char *, char *);
char *Path_GetExt(char *);
void *memset(void *, int, unsigned);
int strcmp(const char *, const char *);
void Model_Load(Mo *, char *, int, int);
void Model_ShowMesh(Mo *, const char *, int);
void Motion_LoadFileMode4(int *, char *);
void Model_AddMotion(Mo *, int *);
void UvAnimData_LoadFileMode4(int *, char *);
void Model_SetUvAnim(Mo *, int *);
void MaterialAnim_LoadFileMode4(int *, char *);
void Model_SetMaterialAnim(Mo *, int *);
void ColorAnim_LoadMode4(int *, char *);
void Model_SetColorAnim(Mo *, int *);
int File_Load(char *, int, int, int, int, int);
void BgField_ApplyCurrentParam(int);
void FieldMap_Update(S *);
void FieldMap_SaveBloom(S *);
}

inline Script *NewScript()
{
    Script *r = 0;
    void *p = Mem_New(0xE0);
    if (p) {
        Script_Init((Script *)p);
        r = (Script *)p;
    }
    return r;
}

extern "C" void FieldMap_Load(void *mapArg, int id, int arg2, int arg3)
{
    S *map = (S *)mapArg;
    int idValue = id;
    char b0[0x100], b1[0x100];
    map->mapId = id;
    sprintf(b0, s_field_new_03d, (map->hideEffects = 0, idValue));
    map->f4 = NewScript();
    if (Area_UsesDungeonPaks(idValue))
        sprintf(b1, s_field_new_03d_1000_dat, idValue);
    else
        sprintf(b1, s_field_new_03d_0000_dat, idValue);
    Script_LoadFile(map->f4, b1);
    map->f4->pc = Script_RunAt(map->f4, map->f4->pc);
    Dir dir;
    FieldDirectory_Ctor(&dir);
    if (BgField_GetId() == idValue) {
        Md *src = BgField_GetModels();
        for (int i = 0; i < 5; i++) {
            Md *d = &map->f0[i];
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
        sprintf(b2, s_field_new_03d_0000_dat, idValue);
        Path_GetDir(b2, b1);
        int n1 = 0, n2 = 0, n3 = 0, n4 = 0, nm = 0;
        int mx = 5;
        for (int i = 0; i < dir.n; i++) {
            char *name = dir.e[i];
            char *ext = Path_GetExt(name);
            if (ext) {
                char b3[0x100];
                memset(b3, 0, 0xFF);
                sprintf(b3, s_fmt_s_s, b1, name);
                if (!strcmp(ext, s_Im)) {
                    if (nm <= mx) {
                        Md *d = &map->f0[nm];
                        if (nm == 0)
                            Model_Load(&d->f10, b3, 0x12, 0);
                        else
                            Model_Load(&d->f10, b3, 2, 0);
                        if (idValue == 0xAC && i == 0)
                            Model_ShowMesh(&d->f10, s_floor00Shape, 0);
                        Model_SetScale(&d->f10, 0.1f);
                        d->f0 |= 1;
                        map->modelColors[i] = d->f10.f1E0;
                        nm++;
                    }
                } else if (!strcmp(ext, s_Imm)) {
                    if (n2 <= mx) {
                        Md *d = &map->f0[nm - 1];
                        Motion_LoadFileMode4(&d->f26C, b3);
                        d->f270 = 0;
                        Model_AddMotion(&d->f10, &d->f26C);
                        Model_PlayMotion(&d->f10, 0.0f, 0, 0, 1, 0);
                        n2++;
                    }
                } else if (!strcmp(ext, s_Imta)) {
                    if (n1 <= mx) {
                        Md *d = &map->f0[nm - 1];
                        UvAnimData_LoadFileMode4(&d->f240, b3);
                        Model_SetUvAnim(&d->f10, &d->f240);
                        n1++;
                    }
                } else if (!strcmp(ext, s_Impt)) {
                    if (n3 <= mx) {
                        Md *d = &map->f0[nm - 1];
                        MaterialAnim_LoadFileMode4(&d->f274, b3);
                        Model_SetMaterialAnim(&d->f10, &d->f274);
                        n3++;
                    }
                } else if (!strcmp(ext, s_Imma)) {
                    if (n4 <= mx) {
                        Md *d = &map->f0[nm - 1];
                        ColorAnim_LoadMode4(&d->f264, b3);
                        Model_SetColorAnim(&d->f10, &d->f264);
                        n4++;
                    }
                } else if (!strcmp(ext, s_bin)) {
                    map->extraFile = 0;
                    map->extraFile = File_Load(b3, 0, 0, -1, 0, 0);
                }
            }
        }
    }
    BgField_ApplyCurrentParam(idValue);
    if (idValue == 0x9D) {
        Md *d = &map->f0[1];
        if (d) {
            Model_ShowMesh(&d->f10, s_ev_hasu_waterShape, 0);
            Model_ShowMesh(&d->f10, s_ev_hasu_under10Shape, 0);
            Model_ShowMesh(&d->f10, s_ev_water_AShape, 0);
            Model_ShowMesh(&d->f10, s_ev_water_BShape, 0);
            Model_ShowMesh(&d->f10, s_ev_hasu_bg01Shape, 0);
            Model_ShowMesh(&d->f10, s_ev_hasuShape, 0);
            Model_ShowMesh(&d->f10, s_ev_hasu_lightShape, 0);
        }
    }
    if (idValue == 0x9E || idValue == 0x9F || idValue == 0xA0 || idValue == 0xA1)
        map->f0[1].f0 &= ~1;
    FieldMap_Update(map);
    FieldMap_SaveBloom(map);
    FieldDirectory_Dtor(&dir, 2);
}
