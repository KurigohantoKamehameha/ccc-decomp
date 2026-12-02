/* 0x08811704 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
s32 func_08811704(void *arg0)
{
  s32 temp_a1;
  s32 temp_a3;
  s32 var_a2;
  ;
  var_a2 = 0;
  if ((((((*((s32 *) (((s8 *) arg0) + 0x220))) != (-1)) && ((*((u8 *) (((s8 *) arg0) + 0x23E))) != 1)) && ((*((u8 *) (((s8 *) arg0) + 0x240))) != 1)) && (((temp_a3 = *((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 8)))) + 0x14)), (temp_a3 < 0x39) != 0)) || (temp_a3 >= 0x98))) && ((((*((f32 *) (((s8 *) arg0) + 0x10))) != 0.0f) || ((*((f32 *) (((s8 *) arg0) + 0x40))) != 0.0f)) || ((*((s32 *) (((s8 *) arg0) + 0x220))) != 3)))
  {
    var_a2 = 1;
  }
  return var_a2 & 0xFF;
}

}

