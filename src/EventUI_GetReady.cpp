extern "C" {

typedef int s32;
typedef signed char s8;
typedef unsigned char u8;
s32 EventUI_GetReady(s32 arg0)
{
  int new_var;
  new_var = arg0 + 0xC4;
  return (s32) (*((u8 *) (((s8 *) new_var) + 1)));
}

}
