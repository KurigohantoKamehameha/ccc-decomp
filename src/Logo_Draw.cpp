#include "game/logo.h"

extern "C" int Surface_Draw(void*, int);
extern "C" void Logo_Draw(Logo* p0){ if (!((p0->fA4 & 0x1) != 0)) { Surface_Draw(((char*)p0 + 80), (p0->fA4 & 0x1)); } return; }
