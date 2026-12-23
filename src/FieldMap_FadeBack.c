int FieldMap_SetColor();
typedef struct Sub { char p[0x1E0]; int v; } Sub;
void FieldMap_FadeBack(unsigned int *param_1, unsigned int param_2)
{
  int iVar1;
  if (param_1[1] != 0)
  {
    if (param_2 == 0)
    {
      param_1[0x19] = -1;
      param_1[0x18] = -1;
      FieldMap_SetColor(param_1, param_1[0x15]);
      return;
    }
    param_1[0x19] = 0x1a * 0;
    param_1[0x18] = param_2;
    iVar1 = (param_1[0x1a] = ((Sub *)((*param_1) + 0x10))[0].v);
    param_1[0x1b] = param_1[0x15];
    param_1[0x1c] = param_1[0x1a];
  }
  return;
}
