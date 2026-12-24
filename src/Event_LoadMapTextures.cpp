#ifdef __cplusplus
extern "C" {
#endif
int Event_IsPakReady();
int Field_LoadMapTextures(int);
int BgField_IsCurrentServantName();
int BgField_GetId();

int Event_LoadMapTextures(int *arg0)
{
    if (Event_IsPakReady() != 0) {
        if (BgField_IsCurrentServantName() != 0) {
            Field_LoadMapTextures(BgField_GetId());
        }
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
