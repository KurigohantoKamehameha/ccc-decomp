typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
float Angle_AbsDiff(float p0, float p1);

undefined4 LookTurn_IsInRange(float *param_1)

{
  float fVar1;

  fVar1 = Angle_AbsDiff(param_1[3],*param_1);
  if (60.0 < fVar1) {
    return 0;
  }
  return 1;
}
