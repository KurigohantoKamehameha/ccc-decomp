#ifndef GAME_CHARA_SOUND_FUNCS_H
#define GAME_CHARA_SOUND_FUNCS_H

extern "C" {
int CharaSound_PlaySe(int groupId, int id, int position, int volume, int pan);
int CharaSound_PlayVoice(int groupId, int id, int pan, int volume);
}

#endif
