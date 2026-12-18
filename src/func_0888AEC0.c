extern const int D_089B7A3C[2];
extern const int D_089B7A44[2];
extern const int D_089B7A4C[2];
extern const int D_089B7A54[2];
extern const int D_089B7A5C[2];
extern const int D_089B7A64[2];
extern const int D_089B7A6C[2];

extern int func_08805A34(void);
extern int func_0888B0C8(void *, int, int);

static inline void AddPair(void *context, const int *pair, unsigned int *total)
{
    unsigned int i = 0;
    do {
        int entry = pair[i];
        *total += func_0888B0C8(context, entry >> 16, entry & 0xFFFF);
        ++i;
    } while (i < 2);
}

int func_0888AEC0(void *context)
{
    unsigned int total = 0;
    switch (func_08805A34()) {
    case 1: AddPair(context, D_089B7A3C, &total); break;
    case 2: AddPair(context, D_089B7A44, &total); break;
    case 3: AddPair(context, D_089B7A4C, &total); break;
    case 4: AddPair(context, D_089B7A54, &total); break;
    case 5: AddPair(context, D_089B7A5C, &total); break;
    case 6: AddPair(context, D_089B7A64, &total); break;
    case 7: AddPair(context, D_089B7A6C, &total); break;
    }
    return (int)total;
}
