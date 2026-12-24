struct C { float r, g, b, a; };
struct O { char p[0x130]; struct C color; };
extern char FieldEffect_Add[];
struct O *EffectSystem_CreateWithCallback(int, int, void *);
void FieldEffect_SpawnWithAlpha(int n){ struct O *o = EffectSystem_CreateWithCallback(0x22C3001, 1, FieldEffect_Add); if (o) { struct C c; c.r = 1.0f; c.g = 1.0f; c.b = 1.0f; c.a = (float)n * 0.25f; o->color = c; } }
