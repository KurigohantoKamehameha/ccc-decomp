#include "game/value_anims.h"

extern "C" {
void KeyAnim_Clear(struct SpeedKeyAnim *);
struct FloatKey *KeyAnim_GetKey(int, int, void *);
float Random_FloatHalf(void);
float SpeedKeys_GetRandom(int);
void KeyAnim_CheckKeys(struct SpeedKeyAnim *, int, int);

void SpeedAnim_Init(SpeedKeyAnim *speedKeyAnim, int k)
{
    KeyAnim_Clear(speedKeyAnim);
    if (k) {
        struct FloatKey *p = KeyAnim_GetKey(k, 0xC, 0);
        float f = Random_FloatHalf();
        float v = 1.0f - f * SpeedKeys_GetRandom(k);
        speedKeyAnim->speed = v;
        speedKeyAnim->baseSpeed = p->value * v;
        KeyAnim_CheckKeys(speedKeyAnim, k, 0xC);
    }
}
}
