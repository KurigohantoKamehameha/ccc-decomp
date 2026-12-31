#include "game/addr.h"
#include "game/unsized.h"
#include "game/character_data.h"
#include "game/chara_data_flags.h"
#include "game/save.h"
#include "game/game_flags.h"
#include "game/chara_funcs.h"
#include "game/file_funcs.h"
#include "game/heap3_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_pak_funcs.h"
#include "game/portrait_funcs.h"
#include "game/tex_pack_funcs.h"
#include "game/uv_anim_pak_funcs.h"
#include "game/chara_data_globals.h"
#include "game/effect_system_funcs.h"

extern "C" {
extern const char s_chr_s_04d_1d_1d_psp_ex_Im_2[UNSIZED];
extern const char s_chr_s_04d_1d_1d_psp_Im_2[UNSIZED];
extern const char s_chr_s_04d_psp_Im_2[UNSIZED];
extern const char s_chr_s_0002_d_ex_mob_2[UNSIZED];
extern const char s_chr_s_0002_d_mob_2[UNSIZED];
extern const char s_chr_s_0002_mob_2[UNSIZED];
extern const char s_chr_s_0005_d_mob_2[UNSIZED];
extern const char s_chr_s_0005_mob_2[UNSIZED];
extern const char s_chr_s_0004_tab_2[UNSIZED];
extern const char s_chr_s_0001_d_ex_txb[UNSIZED];
extern const char s_chr_s_0001_d_txb[UNSIZED];
extern const char s_chr_s_0001_txb[UNSIZED];
extern const char s_effect_field_ef_s_ex_efp[UNSIZED];
extern const char s_effect_field_ef_s_efp[UNSIZED];
}

void Chara_LoadModelFiles(CharacterData *model, int flags, int unused, int motion, unsigned char async)
{
    char path[0x40];
    CharacterData *same = 0;
    if (!(model->flags & CHARA_DATA_LOADED)) {
        model->flags |= flags;
        if (model->costume >= 0) {
            if (model->flags & CHARA_DATA_EX_VERSION)
                sprintf(
                    path, s_chr_s_04d_1d_1d_psp_ex_Im_2, g_CharaNames[model->id], model->variant, model->costume, 0);
            else
                sprintf(path, s_chr_s_04d_1d_1d_psp_Im_2, g_CharaNames[model->id], model->variant, model->costume, 0);
        } else
            sprintf(path, s_chr_s_04d_psp_Im_2, g_CharaNames[model->id], model->variant);
        if (async)
            Model_Load((unsigned int *)model->resource, (UAddr)path, 0x400A, async);
        else
            Model_Load((unsigned int *)model->resource, (UAddr)path, 0xA, 0);
        int id = model->group;
        if (id != -1) {
            for (DListNode *node = g_CharaDataList.next; node != &g_CharaDataList; node = node->next) {
                CharacterData *data = (CharacterData *)node->data;
                if (data != model && data->group == id) {
                    same = data;
                    break;
                }
            }
        }
        if (same) {
            for (int i = 0; i < 8; i++)
                model->motionPaks[i] = MotionPak_AddRef((MotionPak *)same->motionPaks[i]);
            model->uvAnimPak = UvAnimPak_AddRef((UvAnimPak *)same->uvAnimPak);
            model->flags |= CHARA_DATA_SHARES_PAKS;
        } else {
            int num2 = model->costume;
            const char *base = g_CharaNames[id];
            if (num2 >= 0) {
                if (model->flags & CHARA_DATA_EX_VERSION)
                    sprintf(path, s_chr_s_0002_d_ex_mob_2, base, num2);
                else
                    sprintf(path, s_chr_s_0002_d_mob_2, base, num2);
            } else
                sprintf(path, s_chr_s_0002_mob_2, base);
            model->motionPaks[0] = MotionPak_Load(path, async);
            if (model->flags & CHARA_DATA_SECOND_MOTION_PAK) {
                if (model->costume >= 0)
                    sprintf(path, s_chr_s_0005_d_mob_2, base, model->costume);
                else
                    sprintf(path, s_chr_s_0005_mob_2, base);
                model->motionPaks[2] = MotionPak_Load(path, async);
            }
            if (model->flags & CHARA_DATA_UV_ANIM) {
                sprintf(path, s_chr_s_0004_tab_2, base);
                model->uvAnimPak = UvAnimPak_Load(path, 0);
            }
            if (model->flags & CHARA_DATA_TEXTURE_SET) {
                if (model->costume >= 0) {
                    if (model->flags & CHARA_DATA_EX_VERSION)
                        sprintf(path, s_chr_s_0001_d_ex_txb, base, model->costume);
                    else
                        sprintf(path, s_chr_s_0001_d_txb, base, model->costume);
                } else
                    sprintf(path, s_chr_s_0001_txb, base);
                if (async)
                    model->texBank = Heap3_NewTagged(0x10, 1);
                else
                    model->texBank = Mem_New(0x10);
                TexPack_Load(path, (ActorTextures *)model->texBank, async);
            }
            if (((g_GameState.flags) & GAME_DUNGEON) && (model->flags & CHARA_DATA_EFFECT_PACK)) {
                if (model->flags & CHARA_DATA_EX_VERSION)
                    sprintf(path, s_effect_field_ef_s_ex_efp, base);
                else
                    sprintf(path, s_effect_field_ef_s_efp, base);
                model->effectPack = (Addr)File_Load(path, 0, 0, -1, 0, 0);
                if (async)
                    EffectSystem_AddPack((int)model->effectPack, 1, 1);
                else
                    EffectSystem_AddPack((int)model->effectPack, 1, 0);
            }
        }
        if (motion) {
            Addr zero = 0;
            bool on = (model->flags & CHARA_DATA_EX_VERSION) != 0;
            if (Portrait_Load(model->id, (void *)zero, model->costume, on, async))
                model->flags |= CHARA_DATA_PORTRAIT_LOADED;
        }
        model->flags |= CHARA_DATA_LOADED;
    }
}
