#include "game/sound.h"

extern "C" void SeVoice_ReleaseAll(void);
extern "C" void Sound_StopStream(Sound* s){ SeVoice_ReleaseAll(); s->f19C68 = -1; s->f19C6C = -1; s->f19C70 = 0; s->f19C74 = 0; s->f19C78 = 0x7F; s->f19C7C = 0x40; }
