/* 0x088FB2CC — matches SNC 1.2.7503.0 -O2 -Xc=cp. m2c draft tuned by decomp-permuter. */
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
void func_088FD9E8(void *, int, int);
M2C_UNK func_088FD100(void *);
extern M2C_UNK D_FF9B9B9B;
void func_088FB2CC(void *arg0)
{
  long new_var;
  if ((*((s32 *) (((s8 *) arg0) + 4))) != 0)
  {
    *((s8 *) (((s8 *) arg0) + 0x1C0)) = 0;
    *((f32 *) (((s8 *) arg0) + 0x10C)) = 0.0f;
    *((f32 *) (((s8 *) arg0) + 0x14C)) = 0.0f;
    *((f32 *) (((s8 *) arg0) + 0x1A4)) = 0.0f;
    *((f32 *) (((s8 *) arg0) + 0x1B4)) = 0.0f;
    *((s8 *) (((s8 *) arg0) + 0x1C1)) = 0;
    *((s8 *) (((s8 *) arg0) + 0x1C2)) = 0;
    *((s8 *) (((s8 *) arg0) + 0x1C3)) = 0;
    *((f32 *) (((s8 *) arg0) + 0x128)) = 0.0f;
    *((f32 *) (((s8 *) arg0) + 0x12C)) = 0.0f;
    *((M2C_UNK **) (((s8 *) arg0) + 0x1E0)) = &D_FF9B9B9B;
    new_var = 0xFF;
    *((s8 *) (((s8 *) arg0) + 0x144)) = new_var;
    *((s32 *) (((s8 *) arg0) + 0)) = (s32) ((*((s32 *) (((s8 *) arg0) + 0))) | 0x40);
    func_088FD9E8(arg0, 0, 1);
    func_088FD100(arg0);
  }
}

}

