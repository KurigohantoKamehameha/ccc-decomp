#include "game/value_anims.h"
#include "game/key_anim_funcs.h"
#include "game/random_funcs.h"
#include "game/speed_anim_funcs.h"
#include "game/speed_keys_funcs.h"

extern "C" {
void SpeedAnim_Init(SpeedKeyAnim *speedKeyAnim, int k)
{
    KeyAnim_Clear((KeyAnim *)speedKeyAnim);
    if (k) {
        struct FloatKey *p = (FloatKey *)KeyAnim_GetKey(k, 0xC, 0);
        float f = Random_FloatHalf();
        float v = 1.0f - f * SpeedKeys_GetRandom((char *)k);
        speedKeyAnim->speed = v;
        speedKeyAnim->baseSpeed = p->value * v;
        KeyAnim_CheckKeys((KeyAnim *)speedKeyAnim, k, 0xC);
    }
}
}
