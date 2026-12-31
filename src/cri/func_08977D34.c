#include "game/ref.h"

struct Node { REF(struct Node) next; unsigned short count; unsigned short index; int used; REF(void) handle; };
struct Entry { int pad0[2]; unsigned size; REF(unsigned char) data; unsigned flags; int pad14; };
struct Work { REF(void) binder; int pad4[136]; int failed; int broken; int pad22C[4]; REF(struct Entry) entries; int done; int pad244[7]; REF(struct Node) nodes; };
extern int func_08977B2C(struct Work *);
extern void func_0897C300(void *, int *);
extern int func_08977D14(void *);
extern int func_08973284(void *, int, unsigned *);
extern void func_089848EC(int, const char *);
extern void func_08970EB4(void *, int);
extern void func_08977AD4(struct Work *, struct Node *);
extern void func_089777E0(struct Node *, int);
extern const char D_08A22E34[];

static inline unsigned checksum(const unsigned char *data, unsigned size)
{
    unsigned hash = size;
    while (size-- != 0)
        hash = hash * 0x301 + *data++;
    return hash != 0 ? ~hash : ~1;
}

int func_08977D34(struct Work *work)
{
    int errors = 0;
    int pending = 0;
    struct Node *node, *next;
    unsigned i;
    next = work->nodes;
    while (next != 0) {
        node = next;
        next = node->next;
        if (node->used == 1) {
            int status;
            func_0897C300(node->handle, &status);
            if (status == 2) {
                struct Entry *entry = &work->entries[node->index];
                for (i = 0; i < node->count; i++, entry++) {
                    if (work->failed != 0) {
                        errors += node->count - i;
                        break;
                    }
                    if (func_08977D14(work->binder) != 0 && node->count >= 2) {
                        unsigned expected;
                        if (func_08973284(work->binder, entry->flags & 0x3FFFFFFF, &expected) != 0)
                            continue;
                        if (expected != 0 && checksum(entry->data, entry->size) != expected) {
                            func_089848EC(1, D_08A22E34);
                            work->failed = 1;
                            errors++;
                            func_08970EB4(work->binder, 0);
                            continue;
                        }
                    }
                    entry->flags |= 0x40000000;
                }
                work->done += node->count - errors;
            } else if (status == 3) {
                work->broken = 1;
            } else {
                pending++;
                continue;
            }
            node->used = 0;
            node->count = 0;
            node->index = 0;
            func_08977AD4(work, node);
            func_089777E0(node, 0);
        }
    }
    if (work->failed == 0 && work->broken == 0)
        pending += func_08977B2C(work);
    return pending;
}
