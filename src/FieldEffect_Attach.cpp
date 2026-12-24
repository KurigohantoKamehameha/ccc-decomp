struct Actor;
extern "C" int EffectSlots_Attach(int, int, int, int);

extern "C" int FieldEffect_Attach(Actor *actor, int b, int c, int d, float arg4)
{
    return EffectSlots_Attach((int)actor, b, c, d);
}
