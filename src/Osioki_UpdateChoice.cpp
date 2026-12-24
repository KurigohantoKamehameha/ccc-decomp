#include "game/osioki.h"

extern "C" int Osioki_UpdateOneChoice(Osioki*, int);
extern "C" int Osioki_UpdateTwoChoices(Osioki*, int);
extern "C" int Osioki_UpdateChoice(Osioki* p0){ if (!(p0->modeStep != 0)) { int r1 = Osioki_UpdateTwoChoices(p0, p0->modeStep); return r1; } int r0 = Osioki_UpdateOneChoice(p0, p0->modeStep); return r0; }
