extern "C" {

typedef int s32;
typedef s32 M2C_UNK;
M2C_UNK func_08807AD8(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK memcpy(M2C_UNK *, void *, M2C_UNK *);
extern unsigned char D_08AF5E18;
extern M2C_UNK D_08B2984C;
extern M2C_UNK D_339D8;
void func_0880737C(void)
{
  M2C_UNK *new_var;
  func_08807AD8(0, -1, -1);
  new_var = &D_08B2984C;
  memcpy(new_var, (&D_08AF5E18) + 0x5C, &D_339D8);
}

}
