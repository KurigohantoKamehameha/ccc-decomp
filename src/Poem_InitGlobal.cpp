extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
M2C_UNK __record_needed_destruction(M2C_UNK *, M2C_UNK *);
extern M2C_UNK D_08A2962C;
extern M2C_UNK D_08B65660;
void Poem_InitGlobal(void)
{
  *((s32 *) (((s8 *) (&D_08B65660)) + 4)) = (*((s32 *) (((s8 *) (&D_08B65660)) + 0)) = 0);
  __record_needed_destruction(&D_08A2962C, &D_08B65660);
}

}
