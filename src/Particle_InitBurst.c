struct O { char p[0xD4]; float fD4; float fD8; char q[0xE4 - 0xDC]; float fE4; float fE8; };
float Random_FloatSigned(struct O *); float Random_Sign(void); float Random_Float01(void);
void Particle_InitBurst(struct O *o){ o->fD4 = Random_FloatSigned(o) * 360.0f; o->fD8 = Random_Sign() * 3.0f; o->fE4 = Random_Float01(); o->fE8 = Random_Float01(); }
