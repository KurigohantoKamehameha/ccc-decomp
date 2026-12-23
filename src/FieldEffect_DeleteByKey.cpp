extern "C" int EffectSlots_DeleteByKey(int, int, int, int);
extern "C" int FieldEffect_DeleteByKey(int a, int b, int c, int d){ return EffectSlots_DeleteByKey(a, b, c, d); }
