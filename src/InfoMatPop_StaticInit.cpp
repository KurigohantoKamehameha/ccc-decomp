extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
M2C_UNK __record_needed_destruction(M2C_UNK *, M2C_UNK *);
extern M2C_UNK D_08A28B18;
extern M2C_UNK D_08B64FF0;
void InfoMatPop_StaticInit(void)
{
  M2C_UNK *new_var;
  new_var = &D_08B64FF0;
  *((s32 *) (((s8 *) (&D_08B64FF0)) + 0)) = 0;
  *((s32 *) (((s8 *) new_var) + 4)) = 0;
  __record_needed_destruction(&D_08A28B18, &D_08B64FF0);
}

}
