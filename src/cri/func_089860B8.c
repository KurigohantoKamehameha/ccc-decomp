extern int sceDisplayGetVcount();
extern int sceDisplayWaitVblankStartCB();
extern int sceKernelDelayThreadCB(int);
extern int sceDisplayIsVblank();
extern int func_089860B8(int p0)
{
  int r0 = sceDisplayGetVcount();
  if (!((p0 < r0) == 0))
  {
    int r4 = sceDisplayIsVblank();
    if (!(r4 != 0))
    {
      return r0;
    }
    sceKernelDelayThreadCB(1000);
    return r0;
  }
  sceDisplayWaitVblankStartCB();
  r0 = sceDisplayGetVcount();
  int r2 = r0;
  sceKernelDelayThreadCB(1000);
  return r2;
}
