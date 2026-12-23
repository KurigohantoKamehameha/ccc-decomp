extern "C" {

typedef struct S S;
struct S
{
  char pad[0x48];
  int f48;
};
int InstallNotice_IsOpen(S *s)
{
  int new_var;
  int r;
  r = 0;
  new_var = s->f48;
  switch (new_var)
  {
    case 0:
      new_var = r;
      return new_var;

    case 1:

    case 2:

    case 3:
      r = 1 ^ r;
      break;

    default:
      r = r;

  }

  return r;
}

}
