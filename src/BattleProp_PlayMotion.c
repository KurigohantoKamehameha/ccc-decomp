typedef unsigned int undefined4;
typedef unsigned int uint;
void Model_PlayMotion(float param_1, uint *param_2, int param_3, int param_4, volatile int param_5, char param_6);
void BattleProp_PlayMotion(unsigned int *param_1, int param_2, unsigned char param_3)
{
  uint *puVar1;
  if (((undefined4 *) (*param_1)) != ((undefined4 *) 0x0))
  {
    puVar1 = *((uint **) (*param_1));
    if (puVar1 != ((uint *) 0x0))
    {
      { char z = 0; Model_PlayMotion(0.0, puVar1, 1, param_2, param_3 != '\0', z); }
    }
  }
  return;
}
