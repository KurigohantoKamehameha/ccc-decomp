/* 0x0890A918 — matches SNC 1.2.7503.0 -O2 CPP. */
extern "C" {
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
 typedef int code(...); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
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
int func_0890A8A8(float, void *, int, void *);
int func_0890A9FC(...);

undefined4 func_0890A918(float param_1,int *param_2,char *param_3,undefined4 *param_4)

{
  int iVar1;
  int local_20;
  
  if ((*param_2 != 0) && (*(int *)(*param_2 + 0x10) != 0)) {
    local_20 = 0;
    iVar1 = func_0890A9FC(param_2,param_3);
    if ((iVar1 != -1) && (iVar1 < *(int *)(*param_2 + 4))) {
      func_0890A8A8(param_1,param_2,iVar1,&local_20);
      if (local_20 != 0) {
        *param_4 = *(undefined4 *)
                    (*(int *)(*param_2 + 0x10) + *(short *)(local_20 + 4) * 0x30 + 0x20);
        return 1;
      }
    }
  }
  return 0;
}


}

