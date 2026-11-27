/* 0x088B87AC — matches SNC 1.2.7503.0 -O2 -Xc=cp. m2c draft tuned by decomp-permuter. */
extern "C" {

typedef int s32;
typedef unsigned int u32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
typedef double f64;
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
void func_088E4B74(void *, int);
extern s32 D_08A2933C;
void func_088B87AC(void *arg0, unsigned long arg1)
{
  *((s32 *) (((s8 *) arg0) + 4)) = (s32) ((*((s32 *) (((s8 *) arg0) + 4))) | arg1);
  if (arg1 & D_08A2933C)
  {
    func_088E4B74(*((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 0)))) + 4)), 0x200);
  }
}

}

