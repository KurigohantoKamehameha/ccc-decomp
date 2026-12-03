extern "C" {

extern int rand(void);
extern void *g_Sound;
extern const char *D_089BA514[1];
extern void Sound_PlayVoice(void *, const char *, unsigned char, int, void *, int);
inline unsigned short rnd()
{
  unsigned int s = (rand() * 0x343FD) + 0x269EC3;
  return (s >> 16) & 0x7FFF;
}

extern void func_088A76D8(void)
{
  int new_var;
  int new_var2;
  unsigned int i = rnd() % 3u;
  new_var = 1;
  new_var2 = 0;
  Sound_PlayVoice(g_Sound, D_089BA514[i], new_var, new_var2, 0, 0x7F);
}

}
