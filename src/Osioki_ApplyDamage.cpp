#include "game/layout.h"
#include "game/osioki.h"
#include "game/layout_funcs.h"
#include "game/osioki_funcs.h"
#include "game/osioki_globals.h"

extern "C" {

void Osioki_ApplyDamage(Osioki *osioki, int n, int arg2)
{
    if (osioki->hp > 0) {
        int left = osioki->hp - n;
        osioki->hpAnim = 0;
        if (left < 0) {
            osioki->hp = 0;
            osioki->damage = left + n;
        } else {
            osioki->hp = left;
            osioki->damage = n;
        }
        g_OsiokiHp = osioki->hp;
        Layout_PlayMotion(&osioki->hpLayout, 13, 1, 0);
    }
}
}
