extern "C" {

typedef int s32;
typedef s32 M2C_UNK;
void func_088071C8(void);
M2C_UNK memcpy(void *, M2C_UNK *, M2C_UNK *);
extern unsigned char D_08AF5E18;
extern M2C_UNK D_08B2984C;
extern M2C_UNK D_339D8;
void func_088073C0(void)
{
  M2C_UNK *new_var;
  new_var = &D_08B2984C;
  memcpy((&D_08AF5E18) + 0x5C, &D_08B2984C, &D_339D8);
  func_088071C8();
}

}
