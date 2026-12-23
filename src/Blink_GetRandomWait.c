int rand();
int Blink_GetRandomWait(void)
{
  int iVar1;
  unsigned short new_var;
  iVar1 = rand();
  return ((new_var = (((iVar1 * 0x343fd) + 0x269ec3U) >> 0x10) & 0x7fff) % 0x1e) + 0x5a;
}
