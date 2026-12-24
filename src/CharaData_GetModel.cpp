#ifdef __cplusplus
extern "C" {
#endif
int Model_Load(int, int, int, int);
int Model_InitFrom(int, int, int, int);

int CharaData_GetModel(int arg0, int arg1, int arg2, int arg3)
{
    int temp_a3;

    temp_a3 = arg3 & 0xFF;
    if (arg0 != 0) {
        Model_InitFrom(arg1, arg0 + 0x20, 8, temp_a3);
        return 1;
    }
    Model_Load(arg1, arg2, 0, temp_a3);
    return 1;
}

#ifdef __cplusplus
}
#endif
