extern "C" {
extern int D_089B5C74[1], D_089B5D7C[1], D_089B5E84[1], D_089B5F8C[1], D_089B607C[1], D_089B60F4[1];

int Gallery_GetPageTable(void *s, int kind, int **list, int *count)
{
    switch (kind) {
    case 0:
        *list = D_089B5C74;
        *count = 6;
        return 1;
    case 1:
        *list = D_089B5D7C;
        *count = 6;
        return 1;
    case 2:
        *list = D_089B5E84;
        *count = 6;
        return 1;
    case 3:
        *list = D_089B5F8C;
        *count = 6;
        return 1;
    case 4:
        *list = D_089B607C;
        *count = 6;
        return 1;
    case 5:
        *list = D_089B60F4;
        *count = 6;
        return 1;
    }
    return 0;
}
}
