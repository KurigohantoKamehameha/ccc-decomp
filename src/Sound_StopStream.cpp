#include "game/sound.h"

extern "C" void SeVoice_ReleaseAll(void);
extern "C" void Sound_StopStream(Sound* s){ SeVoice_ReleaseAll(); s->queueDelay = -1; s->queuedSe = -1; s->f19C70 = 0; s->f19C74 = 0; s->queuedVolume = 0x7F; s->queuedPan = 0x40; }
