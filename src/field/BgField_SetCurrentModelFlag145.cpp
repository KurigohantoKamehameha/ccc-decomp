
extern "C" {
void BgField_SetModelFlag145(void *, int, int);

extern "C" int BgField_Get(void);

void BgField_SetCurrentModelFlag145(int index, int value)
{
    int flag;
    int bgField;
    flag = value & 0xFF;
    bgField = BgField_Get();
    if (bgField != 0) {
        BgField_SetModelFlag145((void *)bgField, index, flag);
    }
}
}
