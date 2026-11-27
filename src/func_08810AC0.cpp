/* 0x08810AC0 — matches SNC 1.2.7503.0 -O2 -Xc=cp. m2c draft tuned by decomp-permuter. */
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
void func_08810CDC(void *, float);
void func_08810D40(void *);
void func_08810D64(void *);
void func_08810D88(void *);
void func_08810DD0(void *);
int func_08810E9C(void *);
M2C_UNK func_08810F3C(f32, void *, s32);
void func_08810AC0(void *arg0)
{
  s32 new_var;
  f32 temp_f12;
  if ((*((u8 *) (((s8 *) arg0) + 0x242))) != 0)
  {
    *((s8 *) (((s8 *) arg0) + 0x241)) = 0;
    *((u8 *) (((s8 *) arg0) + 0x23E)) = (u8) (*((u8 *) (((s8 *) arg0) + 0x23F)));
    func_08810CDC(arg0, 3.0f);
    func_08810E9C(arg0);
    func_08810D88(arg0);
    func_08810D40(arg0);
    func_08810D64(arg0);
    func_08810DD0(arg0);
    new_var = (s32) (*((s32 *) (((s8 *) arg0) + 0x224)));
    temp_f12 = *((f32 *) (((s8 *) arg0) + 0x234));
    *((s32 *) (((s8 *) arg0) + 0x220)) = new_var;
    *((f32 *) (((s8 *) arg0) + 0x230)) = temp_f12;
    *((s8 *) (((s8 *) arg0) + 0x23C)) = 0;
    *((u8 *) (((s8 *) arg0) + 0x242)) = 0U;
    func_08810F3C(temp_f12, arg0, *((s32 *) (((s8 *) arg0) + 4)));
  }
}

}

