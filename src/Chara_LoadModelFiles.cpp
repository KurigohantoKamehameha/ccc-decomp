#include "game/save.h"
struct Model { int id, f4, flags, variant, f10; char p14[8]; void *f1C; char f20[0x230]; void *tex[8]; void *f270, *f274; };
struct Link { Model *obj; Link *next; };
extern "C" {
extern char g_CharaNames[1][5]; extern Link g_CharaDataList; extern const char s_chr_s_04d_1d_1d_psp_ex_Im_2[1];
extern const char s_chr_s_04d_1d_1d_psp_Im_2[1];
extern const char s_chr_s_04d_psp_Im_2[1];
extern const char s_chr_s_0002_d_ex_mob_2[1];
extern const char s_chr_s_0002_d_mob_2[1];
extern const char s_chr_s_0002_mob_2[1];
extern const char s_chr_s_0005_d_mob_2[1];
extern const char s_chr_s_0005_mob_2[1];
extern const char s_chr_s_0004_tab_2[1];
extern const char s_chr_s_0001_d_ex_txb[1];
extern const char s_chr_s_0001_d_txb[1];
extern const char s_chr_s_0001_txb[1];
extern const char s_effect_field_ef_s_ex_efp[1];
extern const char s_effect_field_ef_s_efp[1];
int sprintf(char *, const char *, ...); void Model_Load(void *, const char *, int, int); void *MotionPak_AddRef(void *); void *UvAnimPak_AddRef(void *); void *MotionPak_Load(const char *, int); void *UvAnimPak_Load(const char *, int);
void *Heap3_NewTagged(int, int); void *Mem_New(int); void TexPack_Load(const char *, void *, int); void *File_Load(const char *, int, int, int, int, int); void EffectSystem_AddPack(void *, int, int); int Portrait_Load(int, int, int, int, int);
}
extern "C" void Chara_LoadModelFiles(Model *model, int flags, int unused, int motion, unsigned char async)
{
    char path[0x40];
    Model *same = 0;
    if (!(model->flags & 2)) {
        model->flags |= flags; if (model->f10 >= 0) {
            if (model->flags & 0x1000) sprintf(path, s_chr_s_04d_1d_1d_psp_ex_Im_2, g_CharaNames[model->id], model->variant, model->f10, 0);
            else sprintf(path, s_chr_s_04d_1d_1d_psp_Im_2, g_CharaNames[model->id], model->variant, model->f10, 0);
        } else sprintf(path, s_chr_s_04d_psp_Im_2, g_CharaNames[model->id], model->variant);
        if (async) Model_Load(model->f20, path, 0x400A, async);
        else Model_Load(model->f20, path, 0xA, 0);
        int id = model->f4;
        if (id != -1) {
            for (Link *n = g_CharaDataList.next; n != &g_CharaDataList; n = n->next) {
                Model *m = n->obj;
                if (m != model && m->f4 == id) { same = m; break; }
            }
        }
        if (same) {
            for (int i = 0; i < 8; i++) model->tex[i] = MotionPak_AddRef(same->tex[i]);
            model->f270 = UvAnimPak_AddRef(same->f270);
            model->flags |= 4;
        } else {
            int num2 = model->f10; const char *base = g_CharaNames[id];
            if (num2 >= 0) {
                if (model->flags & 0x1000) sprintf(path, s_chr_s_0002_d_ex_mob_2, base, num2);
                else sprintf(path, s_chr_s_0002_d_mob_2, base, num2);
            } else sprintf(path, s_chr_s_0002_mob_2, base);
            model->tex[0] = MotionPak_Load(path, async);
            if (model->flags & 0x100) {
                if (model->f10 >= 0) sprintf(path, s_chr_s_0005_d_mob_2, base, model->f10);
                else sprintf(path, s_chr_s_0005_mob_2, base);
                model->tex[2] = MotionPak_Load(path, async);
            }
            if (model->flags & 8) {
                sprintf(path, s_chr_s_0004_tab_2, base);
                model->f270 = UvAnimPak_Load(path, 0);
            }
            if (model->flags & 0x10) {
                if (model->f10 >= 0) {
                    if (model->flags & 0x1000) sprintf(path, s_chr_s_0001_d_ex_txb, base, model->f10);
                    else sprintf(path, s_chr_s_0001_d_txb, base, model->f10);
                } else sprintf(path, s_chr_s_0001_txb, base);
                if (async) model->f274 = Heap3_NewTagged(0x10, 1);
                else model->f274 = Mem_New(0x10);
                TexPack_Load(path, model->f274, async);
            }
            if (((*(int *)&g_GameState.flags) & 0x40) && (model->flags & 0x20)) {
                if (model->flags & 0x1000) sprintf(path, s_effect_field_ef_s_ex_efp, base);
                else sprintf(path, s_effect_field_ef_s_efp, base);
                model->f1C = File_Load(path, 0, 0, -1, 0, 0);
                if (async) EffectSystem_AddPack(model->f1C, 1, 1);
                else EffectSystem_AddPack(model->f1C, 1, 0);
            }
        }
        if (motion) {
            int zero = 0; bool on = (model->flags & 0x1000) != 0; if (Portrait_Load(model->id, zero, model->f10, on, async)) model->flags |= 0x80;
        }
        model->flags |= 2;
    }
}
