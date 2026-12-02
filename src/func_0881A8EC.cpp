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
void *func_08808844(void *);
void *func_088FB184(void *);
int __vec_new(int, int, int, int);
M2C_UNK func_08987F38(M2C_UNK *);
extern M2C_UNK D_08A282F0;
extern M2C_UNK D_08A28310;
extern M2C_UNK D_08A28324;
extern M2C_UNK D_08A28330;
extern M2C_UNK D_08A2833C;
extern M2C_UNK g_ActorMgr;
extern M2C_UNK D_08B64980;
extern M2C_UNK D_08B64BB0;
void func_0881A8EC(void)
{
  __vec_new((s32) (&g_ActorMgr), 4, 0x1C10, (s32) func_08808844);
  func_08987F38(&D_08A28324);
  func_088FB184(&D_08B64980);
  func_08987F38(&D_08A28330);
  func_088FB184(&D_08B64BB0);
  func_08987F38(&D_08A2833C);
  *((f32 *) (((s8 *) (&D_08A28310)) + 8)) = (*((f32 *) (((s8 *) (&D_08A28310)) + 4)) = (*((f32 *) (((s8 *) (&D_08A28310)) + 0)) = (*((f32 *) (((s8 *) (&D_08A282F0)) + 8)) = (*((f32 *) (((s8 *) (&D_08A282F0)) + 4)) = (*((f32 *) (((s8 *) (&D_08A282F0)) + 0)) = 0.0f)))));
}

}
