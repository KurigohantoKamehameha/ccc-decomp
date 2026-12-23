extern "C" {
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
 typedef int code(...); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
int Palette_CopyIf16x32(...);

void CostumePalettes_Copy(void *param_1,void *param_2,void *param_3,void *param_4)

{
  Palette_CopyIf16x32(param_1,param_2);
  Palette_CopyIf16x32((void *)((int)param_1 + 0x40),param_3);
  Palette_CopyIf16x32((void *)((int)param_1 + 0x80),param_4);
  return;
}

}
