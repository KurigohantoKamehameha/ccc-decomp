#include "game/addr.h"
#include "game/unsized.h"
struct Writer
{
  char pad00[0x88];
  int file;
  int f8C;
  int status;
  int f94[4];
  char lock[0x1C];
  int error;
};
extern const char D_08A246CC[UNSIZED];
extern int func_08984348(void *, int);
extern void func_0898005C(Addr);
extern int func_0897FF1C(Addr);
extern int func_0897FF24(Addr);
extern int func_0897FF2C(Addr);
extern void func_0897F584(void *);
extern void func_089848EC(int, const char *);
int func_0897FB74(struct Writer *writer)
{
  int status;
  int result;
  if (writer->status != 1)
  {
    return 2;
  }
  if (func_08984348(writer->lock, 1) == 1)
  {
    return 0;
  }
  status = 1;
  func_0898005C(writer->file);
  switch (func_0897FF1C(writer->file))
  {
    case 0:
      status = 0;
      result = 2;
      break;

    case 2:
      result = func_0897FF24(writer->file);
      result = result == 1;
      break;

    case 1:

    case 3:

    case 4:

    case 5:
      result = 0;
      break;

    case 6:
      status = 2;
      result = 2;
      break;

    case 7:
      status = 3;
      result = 2;
      break;

    default:
      func_089848EC(0, D_08A246CC);
      status = 3;
      result = 2;
      break;

  }

  if (status != 1)
  {
    writer->error = func_0897FF2C(writer->file);
  }
  writer->status = status;
  func_08984348(writer->lock, 0);
  if (status != 1)
  {
    func_0897F584(writer);
  }
  return result;
}
