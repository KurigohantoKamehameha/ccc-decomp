/* 0x0880B348 — matches SNC 1.2.7503.0 -O2. */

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
void func_0880B428(void *, int);
void func_088FDB20(void *, int, void *);
void func_088FDC44(void *, int);
extern M2C_UNK D_089A8260;
extern M2C_UNK D_089A8264;
void func_0880B348(void *arg0)
{
  s32 temp_a0;
  s32 temp_s3;
  s32 var_a0;
  void *temp_s2;
  temp_s3 = *((s32 *) (((s8 *) arg0) + 0x9B4));
  temp_s2 = (void *) (((s8 *) arg0) + 0x3F0);
  if ((temp_s3 >= 0) && (temp_s3 < (*((s32 *) (((s8 *) arg0) + 0x9A8)))))
  {
    func_088FDB20(temp_s2, (s32) (&D_089A8260), (*((s32 *) (((s8 *) arg0) + 0x9AC))) + (temp_s3 * 0x18));
    var_a0 = 1;
    if (temp_s3 != 0)
    {
      var_a0 = 0;
    }
    func_0880B428(arg0, var_a0);
  }
  temp_a0 = *((s32 *) (((s8 *) arg0) + 0x9D4));
  if ((temp_a0 >= 0) && (temp_a0 < (*((s32 *) (((s8 *) arg0) + 0x9C8)))))
  {
 do { func_088FDB20(temp_s2, (s32) (&D_089A8264), (*((s32 *) (((s8 *) arg0) + 0x9CC))) + (temp_a0 * 0x18)); } while (0);
    return;
  }
  func_088FDC44(temp_s2, (s32) (&D_089A8264));
}

