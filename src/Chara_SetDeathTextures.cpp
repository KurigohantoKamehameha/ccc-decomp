#include "game/tex_bank.h"
#include "game/chara_funcs.h"
#include "game/libc_funcs.h"
#include "game/model_funcs.h"
#include "game/pack_file_funcs.h"

extern "C" {
typedef struct Texture
{
    char data[24];
} Texture;

typedef struct DeathTextures
{
    void *model;
    TexBankEntry bank;
    char pad14[8];
    int variant;
} DeathTextures;

extern char s_death_arm_02d[1], s_death_body_02d[1], s_death_face_02d[1], s_death_leg_02d[1];
extern char s_death_arm[1], s_death_body[1], s_death_face[1], s_death_leg[1];
extern char s_heart_02d[1], s_heart[1];

void Chara_SetDeathTextures(void *set, int index)
{
    char name[256];
    int part, i;
    if (!((DeathTextures *)set))
        return;
    switch (((DeathTextures *)set)->variant) {
    case 2:
        for (part = 0; part < 4; ++part) {
            switch (part) {
            case 0:
                sprintf(name, s_death_arm_02d, index + 1);
                break;
            case 1:
                sprintf(name, s_death_body_02d, index + 1);
                break;
            case 2:
                sprintf(name, s_death_face_02d, index + 1);
                break;
            case 3:
                sprintf(name, s_death_leg_02d, index + 1);
                break;
            }
            for (i = 0; i < ((DeathTextures *)set)->bank.count; ++i) {
                if (strstr(PackFile_GetName((ObjFilePack *)(((DeathTextures *)set)->bank.file), i), name)) {
                    switch (part) {
                    case 0:
                        Model_ReplaceTexture((Model *)(((DeathTextures *)set)->model), s_death_arm, (TexRef *)(&((Texture *)((DeathTextures *)set)->bank.textures)[i]));
                        break;
                    case 1:
                        Model_ReplaceTexture((Model *)(((DeathTextures *)set)->model), s_death_body, (TexRef *)(&((Texture *)((DeathTextures *)set)->bank.textures)[i]));
                        break;
                    case 2:
                        Model_ReplaceTexture((Model *)(((DeathTextures *)set)->model), s_death_face, (TexRef *)(&((Texture *)((DeathTextures *)set)->bank.textures)[i]));
                        break;
                    case 3:
                        Model_ReplaceTexture((Model *)(((DeathTextures *)set)->model), s_death_leg, (TexRef *)(&((Texture *)((DeathTextures *)set)->bank.textures)[i]));
                        break;
                    }
                    break;
                }
            }
        }
        break;
    case 3:
        sprintf(name, s_heart_02d, index + 1);
        for (i = 0; i < ((DeathTextures *)set)->bank.count; ++i) {
            if (strstr(PackFile_GetName((ObjFilePack *)(((DeathTextures *)set)->bank.file), i), name)) {
                Model_ReplaceTexture((Model *)(((DeathTextures *)set)->model), s_heart, (TexRef *)(&((Texture *)((DeathTextures *)set)->bank.textures)[i]));
                break;
            }
        }
        break;
    }
}
}
