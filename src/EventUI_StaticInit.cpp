extern "C" {

typedef int s32;
typedef signed char s8;
typedef float f32;
typedef s32 M2C_UNK;
extern f32 g_DefaultTextSize;
extern M2C_UNK g_EventUITextSize;
void EventUI_StaticInit(void)
{
  M2C_UNK *new_var;
  new_var = &g_EventUITextSize;
  *((f32 *) (((s8 *) (&g_EventUITextSize)) + 0)) = (f32) g_DefaultTextSize;
  *((f32 *) (((s8 *) new_var) + 4)) = (f32) g_DefaultTextSize;
}

}
