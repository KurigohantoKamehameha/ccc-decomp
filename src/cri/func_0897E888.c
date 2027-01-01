#include "game/ref.h"

struct File
{
  int f0;
  REF(void) writer;
  int state;
};
extern int func_0897E590(REF(struct File) *);
extern int criFsWriter_Create(REF(void) *);
extern void func_0897FE1C(void *, int);
extern int func_0897F5B4(void *, int, const char *);
extern int func_0897F5F4(void *, long long, long long, int, long long);
extern int func_0897E970(void *);
extern int func_0897F63C(void *, int *);
extern void func_0897E60C(struct File *);
struct File *func_0897E888(int unused, const char *path)
{
    REF(struct File) file;
    if (func_0897E590(&file) != 0)
        return 0;
    if (criFsWriter_Create(&file->writer) != 0)
        return 0;
    func_0897FE1C(file->writer, 0);
    if (func_0897F5B4(file->writer, 0, path) != 0) {
        func_0897E60C(file);
        return 0;
    }
    if (func_0897F5F4(file->writer, 0, 0, 0, 0) != 0) {
        func_0897E60C(file);
        return 0;
    }
    if (func_0897E970(file->writer) != 2) {
        func_0897E60C(file);
        return 0;
    }
    if (func_0897F63C(file->writer, &file->state) != 0) {
        func_0897E60C(file);
        return 0;
    }
    return file;
}
