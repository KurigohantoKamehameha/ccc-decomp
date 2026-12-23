extern "C" {

typedef int s32;
typedef signed char s8;
typedef unsigned char u8;
s32 EventUI_GetShown(s8 *arg0)
{
  u8 *new_var;
  new_var = (u8 *) (((s8 *) arg0) + 0xC4);
  return (s32) (*new_var);
}

}
