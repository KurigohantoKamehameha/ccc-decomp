typedef struct T0
{
  signed char pad0[0xC8];
  short fC8;
  short fCA;
  signed char padCC[0x172];
  short f23E;
} T0;
typedef struct T1
{
  signed char pad0[0xC];
  int fC;
  signed char pad10[0xF];
  unsigned char f1F;
} T1;
extern unsigned char g_EffectTexCount;
void Particle_DrawPoint(T0 *p0, int p1, int p2)
{
  short temp_a0;
  unsigned int n;
  EffectContext_GetEffect();
  temp_a0 = p0->fC8;
  n = 0;
  if (temp_a0 >= 0)
  {
    EffectPack_BindTexture((T1 *) p2, (int) temp_a0, 0, *((int *) (((signed char *) p1) + 0xF4)));
    n = 1;
  }
  if (p0->fCA >= 0)
  {
    n = (n + 1) & 0xFF;
  }
  EffectRender_SetDepthTest((int) p0, KeyAnim_IsFlag4(&p0->pad0[0xC0]));
  if (g_EffectTexCount != n)
  {
    g_EffectTexCount = n;
  }
  Particle_DrawPointShape((int) p0, (int) n, p0->f23E & 0xFFFF);
}
