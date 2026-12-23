struct F { int f0; unsigned int f4; };
extern "C" void Collision_SetEnabled(F* o, unsigned char on){ if (o) { if (on) o->f4 |= 2; else o->f4 &= ~2; } }
