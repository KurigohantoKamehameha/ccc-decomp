int Actor_BlinkTexture();
int Actor_BlinkBone();
int Actor_BlinkShape();
void Actor_UpdateBlink(void *param_1)
{
  unsigned int uVar1;
  if ((*((unsigned int **) (((int) param_1) + 0x948))) != ((unsigned int *) 0x0))
  {
    uVar1 = *(*((unsigned int **) (((int) param_1) + 0x948)));
    if ((uVar1 & 0x10) != 0)
    {
      Actor_BlinkTexture(param_1);
 do { } while (0);
      return;
    }
    if ((uVar1 & 0x4000) != 0)
    {
      Actor_BlinkBone((int) param_1);
      if (((!uVar1) && (!uVar1)) && (!uVar1))
      {
      }
      return;
    }
    if ((uVar1 & 0x10000) != 0)
    {
      Actor_BlinkShape(param_1);
    }
  }
  return;
}
