typedef struct {
    char pad[0xC0]; int mode; int fC4; unsigned int status; char gapCC[0x24];
    unsigned int flags; void *units[4];
} Battle;
extern int func_08841D30(void *);
void func_0884F828(Battle *b)
{
    unsigned int flags = b->flags;
    if (flags & 1) {
        void **units = b->units;
        if (units[0] && func_08841D30(units[0])) {
            unsigned int status = b->status;
            b->mode = 1;
            b->status = status & ~1u;
        } else {
            b->mode = 0;
        }
    } else if (flags & 4) {
        unsigned int status = b->status;
        b->mode = 2;
        b->status = status & ~1u;
    } else if (flags & 2) {
        unsigned int status = b->status;
        b->mode = 2;
        b->status = status & ~1u;
    } else {
        b->mode = 0;
    }
}
