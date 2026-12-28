#ifndef GAME_AREA_ROUTE_FUNCS_H
#define GAME_AREA_ROUTE_FUNCS_H

typedef struct AreaRoute AreaRoute;

#ifdef __cplusplus
extern "C" {
#endif
void AreaRoute_Close(void);
void *AreaRoute_Ctor(AreaRoute *route);
void AreaRoute_Draw(AreaRoute *areaRoute);
void AreaRoute_Dtor(void *route, int flags);
int AreaRoute_Exists(void);
int AreaRoute_IsFinished(void);
void AreaRoute_LoadAssets(AreaRoute *areaRoute);
void AreaRoute_Open(void);
void AreaRoute_ReleasePack(AreaRoute *areaRoute);
void AreaRoute_RequestPack(AreaRoute *areaRoute);
void AreaRoute_Update(AreaRoute *areaRoute);
void AreaRoute_UpdateStub(AreaRoute *areaRoute);
#ifdef __cplusplus
}
#endif

#endif
