typedef struct T0
{
  signed char pad0[0xC8];
  short fC8;
  short fCA;
  signed char padCC[0x172];
  short f23E;
} T0;
typedef struct T1 { char pad[0xF4]; int fF4; } T1;
extern unsigned char D_08AF08AC;
extern int D_08AF08B0;
void EffectPack_BindTexture(void *, int, int, int);
int KeyAnim_IsFlag4(void *);
void EffectRender_SetDepthTest(T0 *, int);
int ParticlePool_GetMatrix(int);
void Particle_DrawShape(T0 *, int, int, int);
void Particle_DrawQuad(T0 *p0, T1 *p1, void *p2)
{
  unsigned int n = 0;
  int m = 0;
  int k;
  if (p0->fC8 >= 0)
  {
    EffectPack_BindTexture(p2, p0->fC8, 0, p1->fF4);
    n = 1;
  }
  if (p0->fCA >= 0)
  {
    if (n == 0) m = 1;
    n = (n + 1) & 0xFF;
  }
  EffectRender_SetDepthTest(p0, KeyAnim_IsFlag4(&p0->pad0[0xC0]));
  if (D_08AF08AC != n) D_08AF08AC = n;
  if (D_08AF08B0 != m) D_08AF08B0 = m;
  k = ParticlePool_GetMatrix(p0->f23E);
  Particle_DrawShape(p0, n, p0->f23E & 0xFFFF, k);
}
