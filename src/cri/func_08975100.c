struct Reader
{
  char pad00[0x28];
  char header[0x138];
  long long offset;
};
extern long long func_08983594(void *);
extern long long func_0898349C(void *);
extern long long func_0898357C(void *);
extern long long func_089835A0(void *);
extern long long func_089834A8(void *);
extern long long func_08983588(void *);
extern int func_08974488(int);
extern int func_08974858(struct Reader *, int, int);
extern int func_089744FC(struct Reader *, int, long long);
extern void func_0897504C(struct Reader *);
int func_08975100(struct Reader *reader, int next, int kind)
{
  int size = 0;
  int buffer;
  int failed = -1;
  switch (kind)
  {
    case 0:
      reader->offset = func_0898349C(reader->header);
      size = func_089834A8(reader->header);
      next = 6;
      break;

    case 1:
      reader->offset = func_08983594(reader->header);
      size = func_089835A0(reader->header);
      next = 8;
      break;

    case 2:
      reader->offset = func_0898357C(reader->header);
      size = func_08983588(reader->header);
      next = 10;
      break;

  }

  size = func_08974488(size);
  buffer = func_08974858(reader, kind, size);
  if (buffer == 0)
  {
    func_0897504C(reader);
    return -1;
  }
  return func_089744FC(reader, buffer, size) == failed ? -1 : next;
}
