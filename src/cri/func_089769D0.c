extern int D_08AF113C[];
extern const char D_08A22A6C[];
extern int func_089848EC(int, const char *);

int func_089769D0(int index, unsigned kind)
{
    int *entry;
    int value;
    switch (kind) {
    case 0:
    default:
        value = D_08AF113C[index];
        break;
    case 0x80:
        entry = &D_08AF113C[index + 1];
        value = *entry;
        break;
    case 0x81:
        entry = &D_08AF113C[index + 2];
        value = *entry;
        break;
    }
    if (value == 0)
        func_089848EC(0, D_08A22A6C);
    return value;
}
