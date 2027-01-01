#include "game/ref.h"
#include "game/addr.h"

struct File
{
  int fd;
  int f04;
  int device;
  REF(const char) path;
  int flags;
  int mode;
  long long size;
  int pad20[6];
  int f38;
  int isClosed;
};
typedef int (*DecryptOpen)(Addr, const char *);
typedef int (*AuthOpen)(Addr, const char *, Addr, Addr);
extern struct File *func_0897871C(int);
extern unsigned func_08978BF8(void) __attribute__((const));
extern void func_08978C10(const char *, int *);
extern short func_08978C68(const char *, int *);
extern void func_08978750(struct File *);
extern void *memset(void *, int, UAddr);
extern void func_089848EC(int, const char *);
extern DecryptOpen func_0897A0E8(void) __attribute__((pure));
extern int func_0897A0F4(const char *);
extern AuthOpen func_0897A284(void) __attribute__((pure));
extern int func_0897A290(const char *);
extern void func_0897A4D4(int);
extern int func_0897A4E0(int, int);
extern int func_08979A9C(void);
extern int func_08979F5C(void);
extern int func_08979F88(void);
extern int func_0897A08C(void);
extern int func_08979C6C(const char *, int, int);
extern int func_0897A0A8(int *);
extern int func_0897A0C8(int, int, int) __attribute__((const));
extern void func_0897A320(struct File *);
extern void func_0897A3E0(struct File *);
extern int func_08979A58(void);
extern int func_08979C94(int);
extern long long func_08979CBC(int, long long, int);
extern void func_0897A314(int);
extern int D_08A2B66C;
extern int D_08A2B670;
extern const char D_08A23410[];
extern const char D_08A232F4[];
extern const char D_08A23330[];
extern const char D_08A23370[];
extern const char D_08A233B0[];
extern const char D_08A233D4[];
extern const char D_08A232D0[];
extern const char D_08A232AC[];
extern const char D_08A23240[];
extern const char D_08A23264[];
extern const char D_08A23288[];
int func_08978DFC(const char *path, unsigned mode, int access, REF(struct File) *result)
{
  struct File *file;
  unsigned size;
  int flags;
  int begin;
  int end;
  int before;
  int after;
  int info[4];
  DecryptOpen decrypt;
  AuthOpen authorize;
  long long length;
  *result = 0;
  file = func_0897871C(0);
  size = func_08978BF8();
  if ((file == 0) || (size < 0x40))
  {
    func_089848EC(0, D_08A23410);
    if (file != 0)
    {
      func_08978750(file);
    }
    return -1;
  }
  memset(file, 0, 0x40);
  file->f38 = 0;
  file->isClosed = 0;
  func_08978C10(path, &file->f04);
  func_08978C68(path, &file->device);
  switch ((unsigned) access)
  {
    case 1:
      flags = 0x602;
      break;

    case 0:
      flags = 1;
      break;

    case 2:
      flags = 3;
      break;

    default:
      flags = 1;
      break;

  }

  switch (mode)
  {
    case 0:
      flags |= 0x100;
      break;

    case 3:
      break;

    case 2:
      flags |= 0xA00;
      break;

    case 1:

    case 4:
      flags |= 0x200;
      break;

    case 5:
      flags |= 0x400;
      break;

  }

  flags |= D_08A2B66C;
  decrypt = func_0897A0E8();
  if ((decrypt != 0) && (func_0897A0F4(path) == 1))
  {
    flags |= 0x40000000;
  }
  authorize = func_0897A284();
  if ((authorize != 0) && (func_0897A290(path) == 1))
  {
    flags |= 0x40000000;
  }
  file->mode = 0x21A4;
  file->path = path;
  file->flags = flags;
  if (file->device == 2)
  {
    func_0897A4D4(1);
    if (func_0897A4E0(0, 0) == 1)
    {
      func_08979A9C();
      func_0897A4D4(0);
      func_08978750(file);
      return -2;
    }
  }
  begin = func_08979F5C();
  before = func_0897A08C();
  file->fd = func_08979C6C(path, flags, 0x21A4);
  end = func_08979F88();
  after = func_0897A0A8(info);
  if (file->device == 2)
  {
    if (file->fd >= 0)
    {
      func_0897A320(file);
      file->isClosed = 0;
    }
    if (func_0897A4E0(begin, end) == 1)
    {
      func_08979A9C();
      func_0897A3E0(file);
      func_0897A4D4(0);
      func_08978750(file);
      return -2;
    }
    if (file->fd < 0)
    {
      D_08A2B670 = file->fd;
      func_0897A4D4(0);
      if (file->fd == 0x80010002)
      {
        func_089848EC(1, D_08A233D4);
        func_08978750(file);
        return -11;
      }
      func_089848EC(1, D_08A233B0);
      func_08978750(file);
      return -1;
    }
  }
  else
    if (file->fd < 0)
  {
    if ((decrypt != 0) && (func_0897A0F4(path) == 1))
    {
      func_089848EC(0, D_08A232F4);
      func_08978750(file);
      return -1;
    }
    if (file->device == 0)
    {
      if ((file->fd == 0x80010002) && (func_0897A0C8(before, after, info[0]) == 1))
      {
        func_089848EC(0, D_08A23330);
        func_08978750(file);
        return -1;
      }
    }
    else
      if (file->fd == 0x80010002)
    {
      func_089848EC(0, D_08A23370);
      func_08978750(file);
      return -1;
    }
    func_08978750(file);
    return func_08979A58();
  }
  if (((decrypt != 0) && (func_0897A0F4(path) == 1)) && (decrypt(file->fd, path) != 0))
  {
    if (func_08979C94(file->fd) != 0)
    {
      func_089848EC(1, D_08A232D0);
    }
    file->isClosed = 1;
    if (file->device == 2)
    {
      func_0897A3E0(file);
      func_0897A4D4(0);
    }
    func_08978750(file);
    return -1;
  }
  if (((authorize != 0) && (func_0897A290(path) == 1)) && (authorize(file->fd, path, 0, 0) != 0))
  {
    if (func_08979C94(file->fd) != 0)
    {
      func_089848EC(1, D_08A232AC);
    }
    file->isClosed = 1;
    if (file->device == 2)
    {
      func_0897A3E0(file);
      func_0897A4D4(0);
    }
    func_08978750(file);
    return -1;
  }
  begin = func_08979F5C();
  length = func_08979CBC(file->fd, 0, 2);
  end = func_08979F88();
  if (file->device == 2)
  {
    if (func_0897A4E0(begin, end) == 1)
    {
      func_08979A9C();
      func_0897A3E0(file);
      func_0897A4D4(0);
      func_08978750(file);
      return -2;
    }
    if (length < 0)
    {
      D_08A2B670 = length;
      func_089848EC(1, D_08A23264);
      if (func_08979C94(file->fd) != 0)
      {
        func_089848EC(1, D_08A23288);
      }
      file->isClosed = 1;
      func_0897A3E0(file);
      func_0897A4D4(0);
      func_08978750(file);
      return -1;
    }
    func_0897A4D4(0);
  }
  else
  {
    if (length < 0)
    {
      if (func_08979C94(file->fd) != 0)
      {
        func_089848EC(1, D_08A23240);
      }
      file->isClosed = 1;
      func_08978750(file);
      return func_08979A58();
    }
    func_0897A314(0);
  }
  file->size = length;
  *result = file;
  return 0;
}
