struct S { unsigned char v; };
extern "C" void EffectModel_SetVisible(S* s, unsigned char x){ s->v = x; }
