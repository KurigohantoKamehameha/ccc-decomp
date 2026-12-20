#include "game/battle_effect_paths.h"

extern "C" char D_089B0910[];
extern "C" int func_0883C668(BattleEffectPath *, const char *, const char *);

extern "C" int func_0883C7B8(BattleEffectPaths *paths, const char *name)
{
    return func_0883C668(&paths->second, name, D_089B0910);
}
