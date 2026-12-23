extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
M2C_UNK __record_needed_destruction(M2C_UNK *, M2C_UNK *);
extern M2C_UNK D_08A28480;
extern M2C_UNK D_08B64E50;
void BattleMem_StaticInit(void)
{
  *((s32 *) (((s8 *) (&D_08B64E50)) + 0xC)) = (*((s32 *) (((s8 *) (&D_08B64E50)) + 8)) = (*((s32 *) (((s8 *) (&D_08B64E50)) + 4)) = (*((s32 *) (((s8 *) (&D_08B64E50)) + 0)) = 0)));
  __record_needed_destruction(&D_08A28480, &D_08B64E50);
}

}
