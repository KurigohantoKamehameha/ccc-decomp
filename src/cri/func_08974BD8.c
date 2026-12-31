#include "game/addr.h"
#include "game/unsized.h"
struct Part { int path, f04; long long offset; int f10, f14, binder; };
struct Reader { int state; char pad04[0x1C]; char f20[8]; char f28[0xA0]; char fC8[0xC]; char fD4[0x48]; char f11C[0x24]; char f140[0xC]; int mode, path, f154; long long offset, f160; int binder, f16C; };
extern const char D_08A22520[UNSIZED];
extern void func_08974A78(struct Reader *);
extern void func_089848EC(int, const char *);
extern int func_089745EC(struct Reader *, int);
extern int func_08973888(struct Part *);
extern void func_08983644(void *);
extern void func_0898344C(void *);
extern void func_08980EEC(void *);
extern void func_089825A8(void *);
extern void func_089825CC(void *);
extern void func_08981630(void *);
extern int func_089744A8(struct Reader *);
extern int func_08976218(struct Reader *);
extern void func_0897524C(struct Reader *);

Addr func_08974BD8(struct Reader *reader, int binder, struct Part *part)
{
    if (reader->state == 0x12 || reader->state == -1) {
        reader->state = 0;
        func_08974A78(reader);
    }
    if (reader->state != 0) {
        func_089848EC(0, D_08A22520);
        return 0;
    }
    func_089745EC(reader, 0);
    reader->f16C = 0;
    reader->f160 = 0;
    if (func_08973888(part) != 0) {
        reader->offset = part->offset;
        reader->path = part->path;
        reader->binder = part->binder;
        reader->mode = 1;
    } else {
        reader->binder = binder;
        reader->offset = 0;
        reader->path = 0;
        reader->mode = 0;
    }
    func_08983644(reader->f20);
    func_0898344C(reader->f28);
    func_08980EEC(reader->fC8);
    func_089825A8(reader->fD4);
    func_089825CC(reader->f140);
    func_08981630(reader->f11C);
    if (func_089744A8(reader) != 0)
        return 0;
    if (func_08976218(reader) == 1)
        reader->state = 1;
    else
        reader->state = 3;
    func_0897524C(reader);
    return 1;
}
