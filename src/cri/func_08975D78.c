struct Entry { int dir, name, size, extract; long long offset; int id, user, crc; };
struct Range { int size, extract; long long offset; };
struct Reader { char pad000[0x28]; char f28[0xA0]; char toc[0x54]; char f11C[0x3C]; long long f158; };
extern int func_08983634(void *);
extern int func_08975EA4(struct Reader *);
extern int func_08975EF0(struct Reader *);
extern int func_08982334(void *, struct Entry *, int, void *);
extern int func_08975B90(struct Reader *, struct Entry *, void *);

int func_08975D78(struct Reader *reader, int id, void *info, struct Range *range)
{
    struct Entry entry;
    int *size;
    if (func_08983634(reader->f28) != 1)
        return 0;
    if (func_08975EA4(reader) != 1 || func_08975EF0(reader) != 1)
        return 0;
    size = &entry.size;
    if (func_08982334(reader->f11C, &entry, id, reader->toc) != 1)
        return 0;
    if (info != 0)
        func_08975B90(reader, &entry, info);
    if (range != 0) {
        range->extract = entry.extract;
        range->size = *size;
        range->offset = entry.offset + reader->f158;
    }
    return 1;
}
