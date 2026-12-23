struct P { int a, b; float f8; };
struct O { int a, b; float f8; float fC; };
void KeyAnim_Clear(struct O *); struct P *KeyAnim_GetKey(int, int, void *); float Random_FloatHalf(void); float func_08956130(int); void KeyAnim_CheckKeys(struct O *, int, int);
void SpeedAnim_Init(struct O *o, int k){ KeyAnim_Clear(o); if (k) { struct P *p = KeyAnim_GetKey(k, 0xC, 0); float f = Random_FloatHalf(); float v = 1.0f - f * func_08956130(k); o->f8 = v; o->fC = p->f8 * v; KeyAnim_CheckKeys(o, k, 0xC); } }
