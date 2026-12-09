typedef struct {
    char *items;
    char pad[0x490];
    int count;
} Info;
typedef struct {
    int f0, f4, count;
} List;
typedef struct {
    Info *info;
    List *list;
    int index;
    unsigned char active;
} State;
extern void func_088FBCA8(void *), func_0883DE60(State *), func_0883DDAC(State *, int, void *);
extern int func_088FD444(void *);
void func_0883E014(State *s)
{
    Info *info = s->info;
    if (info) {
        int i = 0, offset = 0;
        for (; i < info->count; ++i, offset += 0x240) {
            void *item = info->items + offset;
            if (item) {
                func_088FBCA8(item);
                info = s->info;
            }
        }
        if (s->list && s->index >= 0 && func_088FD444(info->items)) {
            int next = s->index + 1;
            int count = s->list->count;
            s->index = next;
            if (next >= count) {
                s->index = -1;
                func_0883DE60(s);
            } else
                func_0883DDAC(s, s->index, 0);
        }
        s->active = 1;
    }
}
