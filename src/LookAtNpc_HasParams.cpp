extern "C" {
int LookAtNpc_FindInTable1(int, int *, int *);
int LookAtNpc_FindInTable2(int, int *, int *);

unsigned int LookAtNpc_HasParams(int id)
{
    int first = 0;
    int second = 0;
    if (LookAtNpc_FindInTable1(id, &first, &second) == 1) {
        return 1;
    }
    return LookAtNpc_FindInTable2(id, &first, &second);
}
}
