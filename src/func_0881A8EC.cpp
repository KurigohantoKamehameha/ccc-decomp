extern "C" {

typedef int s32;
typedef signed char s8;
typedef float f32;
typedef s32 M2C_UNK;
void *func_08808844(void *);
void *func_088FB184(void *);
int __vec_new(int, int, int, int);
M2C_UNK __record_needed_destruction(M2C_UNK *);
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
  __record_needed_destruction(&D_08A28324);
  func_088FB184(&D_08B64980);
  __record_needed_destruction(&D_08A28330);
  func_088FB184(&D_08B64BB0);
  __record_needed_destruction(&D_08A2833C);
  *((f32 *) (((s8 *) (&D_08A28310)) + 8)) = (*((f32 *) (((s8 *) (&D_08A28310)) + 4)) = (*((f32 *) (((s8 *) (&D_08A28310)) + 0)) = (*((f32 *) (((s8 *) (&D_08A282F0)) + 8)) = (*((f32 *) (((s8 *) (&D_08A282F0)) + 4)) = (*((f32 *) (((s8 *) (&D_08A282F0)) + 0)) = 0.0f)))));
}

}
