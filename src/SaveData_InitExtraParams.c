typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
typedef int int3; typedef unsigned int uint3; typedef long long int5; typedef long long int6; typedef long long int7; typedef unsigned long long uint5; typedef unsigned long long uint6; typedef unsigned long long uint7; typedef unsigned long long undefined5; typedef unsigned long long undefined6; typedef unsigned long long undefined7;
typedef struct S_SaveData_InitExtraParams_p1 { int f0; char pad4[0x34]; int f38; undefined1 field_0x3c; char pad3D[0xF]; undefined1 field_0x4c; char pad4D[0x13]; int f60; undefined1 field_0x64; char pad65[0x1B]; undefined1 field_0x80; char pad81[0x4FF]; unsigned char f580; char pad581[0x47]; int f5C8; char pad5CC[0x10]; undefined1 field_0x5dc; char pad5DD[0xF]; int f5EC; } S_SaveData_InitExtraParams_p1;
extern int D_08A1C848;
extern char D_08A1C858[1];
extern char D_08A1D03C[1];
extern char D_08A1D090[1];
extern char D_08A1D09C[1];
extern int D_08A29A54;
extern int D_08A29B10;
int SaveData_SetSystemParams();
int memcpy();
int memset();
int strcpy();

void SaveData_InitExtraParams(int p0,S_SaveData_InitExtraParams_p1 *p1)

{
  memset((int)p1,0,0x600);
  SaveData_SetSystemParams(D_08A29B10,p1);
  p1->f0 = 0x600;
  p1->f38 = 1;
  strcpy(&p1->field_0x3c,D_08A1D09C);
  strcpy(&p1->field_0x4c,D_08A1D03C);
  p1->f60 = (int)D_08A1C858;
  strcpy(&p1->field_0x64,D_08A1D090);
  strcpy(&p1->field_0x80,D_08A29A54);
  p1->f580 = '\x05';
  memcpy(&p1->field_0x5dc,&D_08A1C848,0x10);
  p1->f5EC = 0;
  p1->f5C8 = 3;
  return;
}
