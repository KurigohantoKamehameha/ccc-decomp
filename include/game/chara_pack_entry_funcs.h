#ifndef GAME_CHARA_PACK_ENTRY_FUNCS_H
#define GAME_CHARA_PACK_ENTRY_FUNCS_H

typedef struct CharaPackInfo CharaPackInfo;

#ifdef __cplusplus
extern "C" {
#endif
void CharaPackEntry_CreateActor(CharaPackInfo *info);
CharaPackInfo *CharaPackEntry_Ctor(CharaPackInfo *info);
void CharaPackEntry_Dtor(CharaPackInfo *info, int p1);
void CharaPackEntry_Reload(CharaPackInfo *info);
void CharaPackEntry_SaveTransform(CharaPackInfo *info);
void CharaPackEntry_SetAlias(CharaPackInfo *info, const char *alias);
void CharaPackEntry_Setup(CharaPackInfo *request, int arg74, int arg78, int character, int kind, int arg80, int arg84, unsigned char argA8, int argA4, int arg90, int arg98, int variant, int arg8C, int spawn, unsigned char argA9, unsigned char argAA, unsigned char immediate, unsigned char skipPack, unsigned char argB0, unsigned char argB1);
void CharaPackEntry_SetupMaster(CharaPackInfo *info);
void CharaPackEntry_SetupNpc(CharaPackInfo *info);
void CharaPackEntry_SetupServant(CharaPackInfo *info);
void CharaPackEntry_Update(CharaPackInfo *info);
#ifdef __cplusplus
}
#endif

#endif
