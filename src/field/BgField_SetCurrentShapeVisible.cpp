
extern "C" {
void BgField_SetShapeVisible(void *, int, int, int);

extern "C" int BgField_Get(void);

void BgField_SetCurrentShapeVisible(int index, int name, int visible)
{
    int flag;
    int bgField;
    flag = visible & 0xFF;
    bgField = BgField_Get();
    if (bgField != 0) {
        BgField_SetShapeVisible((void *)bgField, index, name, flag);
    }
}
}
