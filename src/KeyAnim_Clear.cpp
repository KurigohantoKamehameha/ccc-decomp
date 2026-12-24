#include "game/key_anim.h"

extern "C" void KeyAnim_Clear(KeyAnim *keyAnim)
{
    keyAnim->flags = 0;
    keyAnim->time = 0.0f;
    keyAnim->key = 0;
}
