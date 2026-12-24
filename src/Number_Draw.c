typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern char g_NumberDigitImages[1];
void Number_DrawEx(int param_1, float * param_2, float * param_3, int param_4, int param_5, uint param_6, int param_7, int param_8, int iStackX_0, uint uStackX_4, int iStackX_8);

void Number_Draw(float *param_1,int param_2,int param_3,uint param_4,int param_5,int param_6,
                  int param_7)

{
  float local_20 [4];

  local_20[0] = 12.0;
  local_20[1] = 20.0;
  Number_DrawEx((int)g_NumberDigitImages,local_20,param_1,param_2,param_3,param_4,param_5,param_6,param_7,0,0);
  return;
}
