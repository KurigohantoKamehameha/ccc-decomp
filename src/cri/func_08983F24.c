#include "game/ref.h"
#include "game/unsized.h"
struct File { int memory, f4; long long size; char pad10[8]; };
extern const char D_08A24DB8[UNSIZED], D_08A24D70[UNSIZED], D_08A24CD0[UNSIZED], D_08A24CF4[UNSIZED], D_08A24D18[UNSIZED];
extern void func_08984A78(int, const char *, int);
extern void func_08984910(int, const char *, const char *);
extern void func_089848EC(int, const char *);
extern int func_089845C8(const char *);
extern int func_089841D0(const char *, int, int *);
extern struct File *func_0897871C(int *);
extern void func_0898464C(void *, int, int);

int func_08983F24(const char *path, int a, int b, REF(struct File) *out)
{
    int used, error, length, address;
    long long size;
    struct File *file;
    if (path == 0 || out == 0) {
        func_08984A78(0, D_08A24DB8, -2);
        return -1;
    }
    length = func_089845C8(path);
    if (length < 0) {
        func_08984910(0, D_08A24D70, path);
        return -1;
    }
    address = func_089841D0(path + 10, length - 10, &used);
    if (address == 0) {
        func_089848EC(0, D_08A24CD0);
        return -1;
    }
    size = (unsigned)func_089841D0(path + used + 11, length - used - 11, &used);
    if (size < 0 || used <= 0) {
        func_089848EC(0, D_08A24CF4);
        return -1;
    }
    file = func_0897871C(&error);
    if (file == 0) {
        func_089848EC(0, D_08A24D18);
        return -1;
    }
    func_0898464C(file, 0, 0x18);
    file->memory = address;
    file->size = size;
    *out = file;
    return 0;
}
