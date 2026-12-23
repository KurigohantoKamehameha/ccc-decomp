typedef unsigned int uint;
void func_088FE7C8(void *, float);
void func_088FE7D0(void *, float);
void func_088FE7D8(void *, float);
void BgField_SetModelScroll(float param_1, int param_2, int param_3)
{
  uint *puVar1;
  uint *p0;
  puVar1 = (uint *) ((*((int *) (param_2 + 8))) + (param_3 * 0x6c0));
  if ((puVar1 != ((uint *) 0x0)) && ((p0, ((*puVar1) & 1) != 0)))
  {
    func_088FE7C8(puVar1 + 4, param_1);
    func_088FE7D0(puVar1 + 4, param_1);
    func_088FE7D8(puVar1 + 4, param_1);
  }
  return;
}
