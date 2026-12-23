extern "C" int EffectSlots_DeleteFirstById(int, int, int, int);
extern "C" int FieldEffect_DeleteFirstById(int a, int b, int c, int d){ return EffectSlots_DeleteFirstById(a, b, c, d); }
