typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
float func_0890FB48(float p0, float p1);

undefined4 func_08810220(float *param_1)

{
  float fVar1;

  fVar1 = func_0890FB48(param_1[3],*param_1);
  if (60.0 < fVar1) {
    return 0;
  }
  return 1;
}
