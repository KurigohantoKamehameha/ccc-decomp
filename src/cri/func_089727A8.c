#include "game/ref.h"
#include "game/addr.h"

struct Source {
    int f0;
    char pad04[0x14];
    int f18;
    int id;
    char pad20[0x1CC];
    unsigned flags;
};
struct Node {
    char pad00[0x1C];
    int kind;
    char pad20[0x1C];
    REF(struct Source) source;
};
struct Info {
    int f0;
    char pad04[0x14];
    int f18;
};
struct Out {
    REF(struct Info) info;
    char pad04[0xC];
    int f10;
    char pad14[0x10];
    int f24;
};
extern void func_08973B44(Addr, int *);
extern struct Node *func_08974404(Addr);

int func_089727A8(struct Node *node, struct Out *out)
{
    struct Source *source;
    int count;
    if (node->kind != 2)
        return 1;
    source = node->source;
    if (!(source->flags & 2))
        return 1;
    func_08973B44(source->id, &count);
    if (count == 0) {
        out->f10 = 0;
        out->f24 = 0;
    }
    if (out->info == 0)
        return 0;
    node = func_08974404(source->id);
    if (node != 0) {
        struct Source *other = node->source;
        int f18 = other->f18;
        out->info->f0 = other->f0;
        out->info->f18 = f18;
    }
    return 0;
}
