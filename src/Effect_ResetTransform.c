#include "game/funcs.h"
#include "game/protos.h"
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
typedef int int3; typedef unsigned int uint3; typedef long long int5; typedef long long int6; typedef long long int7; typedef unsigned long long uint5; typedef unsigned long long uint6; typedef unsigned long long uint7; typedef unsigned long long undefined5; typedef unsigned long long undefined6; typedef unsigned long long undefined7;
typedef struct S_func_08954330_p0 { char pad0[0xC]; float fC; undefined1 field_0x10; char pad11[0x3F]; undefined1 field_0x50; char pad51[0x3F]; unsigned short f90; char pad92[0x4A]; int fDC; int fE0; int fE4; int fE8; char padEC[0xC]; int fF8; int fFC; int f100; float f104; undefined1 field_0x108; char pad109[0xB]; undefined1 field_0x114; char pad115[0xB]; undefined1 field_0x120; char pad121[0xF]; float f130; float f134; float f138; float f13C; unsigned char f140; char pad141[0x23]; int f164; } S_func_08954330_p0;
void * func_08998788(void *, float, float, float);

void Effect_ResetTransform(S_func_08954330_p0 *p0)

{
  p0->fC = 0.0;
  p0->f90 = 0;
  p0->fF8 = 0;
  p0->fFC = 0;
  p0->f100 = 0;
  p0->f104 = 1.0;
  p0->f164 = -1;
  Vfpu_Mat4Identity(&p0->field_0x10);
  Vfpu_Mat4Identity(&p0->field_0x50);
  func_08998788(&p0->field_0x108,0.0,0.0,0.0);
  func_08998788(&p0->field_0x114,0.0,0.0,0.0);
  func_08998788(&p0->field_0x120,1.0,1.0,1.0);
  p0->f13C = 1.0;
  p0->f138 = 1.0;
  p0->f134 = 1.0;
  p0->f130 = 1.0;
  p0->f140 = '\0';
  p0->fDC = 0;
  p0->fE0 = 0;
  p0->fE4 = 0;
  p0->fE8 = 0;
  return;
}
