#include "game/funcs.h"
struct SO { char pad[0xA4]; int ids[0xF1]; };
extern "C" void Sound_SilenceStreams(SO*);
extern "C" int Sound_ReleaseAllBanks(SO* o){ int r = 1; int i; Sound_SilenceStreams(o); for (i = 0; i < 0xF1; i++) { if (o->ids[i] != -1) Sound_FreeBank((int)(o), i); } return r; }
