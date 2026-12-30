#include "game/unsized.h"
struct Reader { char pad00[0x28]; char header[0x17C]; int f1A4; int loader, path, binder; int f1B4; long long base; };
extern const char D_08A2296C[UNSIZED], D_08A22930[UNSIZED];
extern long long func_08983594(void *);
extern long long func_0898349C(void *);
extern long long func_0898357C(void *);
extern long long func_089835A0(void *);
extern long long func_089834A8(void *);
extern long long func_08983588(void *);
extern int func_08974488(int);
extern int func_08974858(struct Reader *, int, int);
extern int func_0897B06C(int, int, int, long long, long long, int, long long);
extern void func_089748D0(struct Reader *, int);
extern void func_08984910(int, const char *, int);

int func_0897642C(struct Reader *reader, int kind)
{
    long long offset = 0;
    int size = 0;
    int buffer;
    if (kind == 1) {
        offset = func_0898357C(reader->header);
        size = func_08983588(reader->header);
    } else if (kind == 0) {
        offset = func_0898349C(reader->header);
        size = func_089834A8(reader->header);
    } else if (kind == 2) {
        offset = func_08983594(reader->header);
        size = func_089835A0(reader->header);
    }
    size = func_08974488(size);
    buffer = func_08974858(reader, 0, size);
    if (buffer == 0) {
        reader->f1A4 = 1;
        func_08984910(1, D_08A2296C, kind);
        return 3;
    }
    if (func_0897B06C(reader->loader, reader->path, reader->binder, reader->base + offset, size, buffer, size) == -1) {
        func_089748D0(reader, 0);
        reader->f1A4 = 1;
        func_08984910(1, D_08A22930, kind);
        return 3;
    }
    return 1;
}
