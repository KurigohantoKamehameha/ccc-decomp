struct Entry { int size, extract; long long offset; };
struct Info { int name, dir, size, extract; long long offset; int id, f1C, f20, f24; };
struct Reader { char pad00[0x28]; char header[0xF4]; char f11C[0x3C]; long long base; };
struct Found { int f0, size, extract; long long offset; int f18; };
extern int func_08983634(void *);
extern int func_08975D78(struct Reader *, int, struct Info *, struct Entry *);
extern int func_08975EF0(struct Reader *);
extern int func_0898240C(void *, struct Found *, int);

int func_089759E4(struct Reader *reader, struct Info *info, struct Entry *entry, int id)
{
    struct Found found;
    if (func_08983634(reader->header) == 1) {
        if (func_08975D78(reader, id, info, entry) == 1)
            return 1;
    } else if (func_08975EF0(reader) == 1 && func_0898240C(reader->f11C, &found, id) != 0) {
        if (entry != 0) {
            entry->extract = found.extract;
            entry->size = found.size;
            entry->offset = found.offset + reader->base;
        }
        if (info != 0) {
            info->id = id;
            info->extract = found.extract;
            info->size = found.size;
            info->name = 0;
            info->dir = 0;
            info->f1C = 0;
            info->offset = found.offset + reader->base;
            info->f20 = found.f18;
        }
        return 1;
    }
    if (entry != 0) {
        ((int *)entry)[0] = 0;
        ((int *)entry)[1] = 0;
        ((int *)entry)[2] = 0;
        ((int *)entry)[3] = 0;
    }
    if (info != 0) {
        ((int *)info)[0] = 0;
        ((int *)info)[1] = 0;
        ((int *)info)[2] = 0;
        ((int *)info)[3] = 0;
        ((int *)info)[4] = 0;
        ((int *)info)[5] = 0;
        ((int *)info)[6] = 0;
        ((int *)info)[7] = 0;
        ((int *)info)[8] = 0;
        ((int *)info)[9] = 0;
    }
    return 0;
}
