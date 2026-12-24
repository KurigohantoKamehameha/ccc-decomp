#ifndef GAME_CHARA_SOUND_FUNCS_H
#define GAME_CHARA_SOUND_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int CharaSound_PlaySe(int groupId, int id, int position, int volume, int pan);
int CharaSound_PlayVoice(int groupId, int id, int pan, int volume);
#ifdef __cplusplus
}
#endif

#endif
