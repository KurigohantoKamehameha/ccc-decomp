/* 0x08808344 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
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
void *func_08826A40(void *);
extern unsigned char D_08AF5E18;
extern M2C_UNK D_08B28D4C;
extern M2C_UNK D_08B2A6A0;
extern M2C_UNK D_08B5C724;
void func_08808344(void)
{
  func_08826A40((&D_08AF5E18) + 0xEB0);
  func_08826A40(&D_08B28D4C);
  func_08826A40(&D_08B2A6A0);
  func_08826A40(&D_08B5C724);
}

}

