int Actor_BlinkTexture();
int Actor_BlinkBone();
int Actor_BlinkShape();
void Actor_UpdateBlink(void *actor)
{
  unsigned int uVar1;
  if ((*((unsigned int **) (((int) actor) + 0x948))) != ((unsigned int *) 0x0))
  {
    uVar1 = *(*((unsigned int **) (((int) actor) + 0x948)));
    if ((uVar1 & 0x10) != 0)
    {
      Actor_BlinkTexture(actor);
 do { } while (0);
      return;
    }
    if ((uVar1 & 0x4000) != 0)
    {
      Actor_BlinkBone((int) actor);
      if (((!uVar1) && (!uVar1)) && (!uVar1))
      {
      }
      return;
    }
    if ((uVar1 & 0x10000) != 0)
    {
      Actor_BlinkShape(actor);
    }
  }
  return;
}
