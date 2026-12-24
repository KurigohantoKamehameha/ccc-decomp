struct File {
    char pad00[8];
    long long start;
    char pad10[8];
    unsigned size;
    unsigned position;
    long long offset;
};
extern const char D_08A24348[];
extern void func_08984A78(int, const char *, int);
extern long long func_0897EA68(struct File *);

static inline int isValid(struct File *file)
{
    return file != 0;
}

long long func_0897EACC(struct File *file, long long offset, int origin)
{
    long long target;
    if (!isValid(file)) {
        func_08984A78(0, D_08A24348, -2);
        return -1;
    }
    switch (origin) {
    case 0:
        target = offset;
        break;
    case 1:
        target = func_0897EA68(file) + offset;
        break;
    default:
        target = file->start + offset;
        break;
    }
    if (target < 0)
        target = 0;
    if (target < file->offset || target > file->offset + file->size) {
        file->offset = target;
        file->position = 0;
        file->size = 0;
    } else {
        file->position = target - file->offset;
    }
    return 0;
}
