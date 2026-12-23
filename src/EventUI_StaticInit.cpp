extern "C" {

typedef int s32;
typedef signed char s8;
typedef float f32;
typedef s32 M2C_UNK;
extern f32 D_089BB8B0;
extern M2C_UNK D_08A28910;
void EventUI_StaticInit(void)
{
  M2C_UNK *new_var;
  new_var = &D_08A28910;
  *((f32 *) (((s8 *) (&D_08A28910)) + 0)) = (f32) D_089BB8B0;
  *((f32 *) (((s8 *) new_var) + 4)) = (f32) D_089BB8B0;
}

}
