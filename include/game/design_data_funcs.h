#ifndef GAME_DESIGN_DATA_FUNCS_H
#define GAME_DESIGN_DATA_FUNCS_H

typedef struct DesignData DesignData;
typedef struct DesignMarker DesignMarker;
typedef struct DesignModel DesignModel;
typedef struct DesignPart DesignPart;

#ifdef __cplusplus
extern "C" {
#endif
DesignMarker *DesignData_FindMarker(DesignData *designData, int id);
DesignMarker *DesignData_FindMarkerByData(DesignData *designData, int id);
DesignMarker *DesignData_FindScriptMarker(DesignData *designData, int id);
DesignMarker *DesignData_FindStartMarker(DesignData *designData, int id);
void DesignData_Free(void *data);
DesignMarker *DesignData_GetMarker(DesignData *designData, int index);
int DesignData_GetMarkerCount(DesignData *designData);
DesignModel *DesignData_GetModel(DesignData *designData, int index);
int DesignData_GetModelCount(DesignData *designData);
short DesignData_GetModelFlags(DesignData *designData, int index);
int DesignData_GetModelInstances(DesignData *designData, int index);
DesignPart *DesignData_GetPart(DesignData *designData, int index);
int DesignData_GetPartCount(DesignData *designData);
void *DesignData_Load(char *path);
#ifdef __cplusplus
}
#endif

#endif
