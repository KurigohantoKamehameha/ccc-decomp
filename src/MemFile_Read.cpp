extern "C" {
typedef unsigned int uint;
typedef unsigned int size_t;
int memcpy(...);

size_t MemFile_Read(int param_1, uint param_2, void *param_3, int param_4, size_t param_5)
{
    uint new_var;
    void *new_var2;
    if (param_1 == 0) {
        return 0;
    }
    new_var2 = (void *)(param_1 + param_4);
    if (param_2 < (param_4 + param_5)) {
        new_var = param_2;
        param_5 = param_5 - ((param_4 + param_5) - new_var);
    }
    memcpy(param_3, new_var2, param_5);
    return param_5;
}
}
