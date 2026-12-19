struct Script;
typedef int (*OpFn)(struct Script *);
struct Script {
    unsigned int flags;
    int f4;
    int *pc;
    int fC;
    int f10;
    void *entry;
    char pad0[0x78 - 0x18];
    int child_count;
    struct Script *children;
    char pad1[0xE0 - 0x80];
};
extern OpFn g_ScriptOpGroups[256];
void Script_RunAt(struct Script *, void *);
void func_0891FF2C(struct Script *);
int Script_Update(struct Script *s, int flag) {
    int i;
    if (s->entry) Script_RunAt(s, s->entry);
    while (s->pc) {
        if (!g_ScriptOpGroups[*s->pc & 0xFF](s)) break;
    }
    if (s->flags & 1) return 0;
    for (i = 0; i < s->child_count; i++) {
        if (s->children[i].entry) Script_RunAt(&s->children[i], s->children[i].entry);
        while (s->children[i].pc) {
            if (!g_ScriptOpGroups[*s->children[i].pc & 0xFF](&s->children[i])) break;
        }
    }
    if (flag) func_0891FF2C(s);
    return 1;
}
