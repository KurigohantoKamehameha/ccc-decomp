struct O { char p[0x448]; int a[8]; float b[8]; };
void GameCamera_SetShotBlend(struct O *o, int i, float v, int x){ if (i < 0 || (unsigned int)i >= 8) return; if (v < 0.0f) v = 0.0f; else if (!(v <= 1.0f)) v = 1.0f; o->a[i] = x; o->b[i] = v; }
