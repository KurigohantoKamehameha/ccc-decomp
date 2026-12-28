#ifndef GAME_BG_SOUND_BANK_LIST_FUNCS_H
#define GAME_BG_SOUND_BANK_LIST_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int BgSoundBankList_GetCopyTag(void);
void BgSoundBankList_Reserve(void *list, unsigned int count);
#ifdef __cplusplus
}
#endif

#endif
