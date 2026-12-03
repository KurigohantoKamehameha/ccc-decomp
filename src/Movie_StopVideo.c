typedef unsigned int undefined4;
extern int D_08ADFD58;
int func_08916BBC();
int func_089173B4();
int func_089174D0();
int func_08917538();
int func_089175AC();
int sceMpegAvcDecodeStopYCbCr();
int Movie_StopVideo(undefined4 param_1, undefined4 *param_2)
{
  int iVar1;
  undefined4 local_20;
  undefined4 local_1c;
  volatile int local_18;
  iVar1 = func_08917538(*param_2);
  if (!iVar1)
  {
    iVar1 = 1;
  }
  else
  {
    func_089173B4(*param_2, &local_20);
    D_08ADFD58 = local_20;
    iVar1 = sceMpegAvcDecodeStopYCbCr(param_1, &D_08ADFD58, &local_18);
    if ((iVar1 == 0) && ((iVar1 = 0, local_18 > 0)))
    {
      func_08916BBC(param_2, &local_1c);
      func_089175AC(*param_2, local_1c);
      func_089174D0(*param_2);
      iVar1 = 0;
    }
  }
  return iVar1;
}
