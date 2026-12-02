typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
#define true 1
#define false 0
#define CONCAT11(a,b) ((unsigned short)(((unsigned)(a)<<8)|(unsigned char)(b)))
#define CONCAT22(a,b) ((unsigned)(((unsigned)(a)<<16)|(unsigned short)(b)))
#define CONCAT44(a,b) ((((unsigned long long)(a))<<32)|(unsigned)(b))
#define SUB41(x,n) ((unsigned char)((x)>>((n)*8)))
#define SUB42(x,n) ((unsigned short)((x)>>((n)*8)))
#define SUB84(x,n) ((unsigned)((x)>>((n)*8)))
#define ZEXT14(x) ((unsigned)(unsigned char)(x))
#define ZEXT24(x) ((unsigned)(unsigned short)(x))
#define SEXT14(x) ((int)(signed char)(x))
#define SEXT24(x) ((int)(short)(x))
#define ZEXT48(x) ((unsigned long long)(unsigned)(x))
#define SEXT48(x) ((long long)(int)(x))
#define CARRY4(a,b) ((unsigned)(a) + (unsigned)(b) < (unsigned)(a))
extern int g_ServantParamTbl;
extern int g_ServantAtkTbl;
extern int g_MasterParamTbl;
extern int g_EnemyParamTbl;
extern int g_AtkDataTbl;
extern int g_EnemyAtkTbl;
extern int g_MySvtSkillTbl;
extern int g_SkillDataTbl;
extern int g_ChaDataText;
extern int D_08A28384;
extern int D_08A28388;
undefined4 func_0890C958(int param_1);

void func_08823BC0(void)

{
  D_08A28388 = 0;
  func_0890C958(D_08A28384);
  func_0890C958(g_ServantParamTbl);
  func_0890C958(g_MasterParamTbl);
  func_0890C958(g_EnemyParamTbl);
  func_0890C958(g_AtkDataTbl);
  func_0890C958(g_EnemyAtkTbl);
  func_0890C958(g_MySvtSkillTbl);
  func_0890C958(g_ServantAtkTbl);
  func_0890C958(g_SkillDataTbl);
  func_0890C958(g_ChaDataText);
  return;
}
