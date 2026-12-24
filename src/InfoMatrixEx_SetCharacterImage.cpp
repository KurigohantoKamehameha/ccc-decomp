#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/info_matrix.h"
extern "C" {
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
 typedef int code(...); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern char s_mtx_cha_s[1];

void InfoMatrixEx_SetCharacterImage(InfoMatrix *param_1,int param_2)

{
  Layout *p0;

  p0 = (Layout *)((void *)((char *)&param_1->layout));
  if (param_2 < 0) {
    Layout_ShowPartNamed(p0,(int)s_mtx_cha_s,'\0');
  }
  else {
    Layout_ShowPartNamed(p0,(int)s_mtx_cha_s,'\x01');
    Layout_SetPartNamed(p0,(int)s_mtx_cha_s,param_2);
  }
  return;
}

}
