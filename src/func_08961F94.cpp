extern "C" {

typedef int s32;
int BgField_Get(void);
void func_0895FA50(void *, int);
void func_08961F94(s32 arg0)
{
  int new_var;
  s32 temp_v0;
  new_var = arg0 & 0xFF;
  temp_v0 = BgField_Get();
  if (temp_v0 != 0)
  {
    func_0895FA50((void *) temp_v0, new_var);
  }
}

}
