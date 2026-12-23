typedef unsigned int uint;
void FieldMap_SetColor(int *param_1, uint param_2);
typedef struct Sub { char p[0x1E0]; int v; } Sub;
void FieldMap_FadeDark(unsigned int *param_1, int param_2)
{
  int iVar1;
  if (param_1[1] != 0)
  {
    if (param_2 == 0)
    {
      param_1[0x19] = -1;
      param_1[0x18] = -1;
      FieldMap_SetColor(param_1, 0xff282828);
      return;
    }
    param_1[0x19] = 0;
    param_1[0x18] = param_2;
    param_1[0x1a] = (iVar1 = ((Sub *)((*param_1) + 0x10))[0].v);
    param_1[0x1b] = -0xd7d7d8;
    param_1[0x1c] = param_1[0x1a];
  }
  return;
}
