#include "game/design_data.h"
#include "game/design_data_funcs.h"
#include "game/design_parts.h"
#include "game/file_funcs.h"

void *DesignData_Load(char *path)
{
    DesignData *model = (DesignData *)File_Load(path, 0, 0, -1, 0, 0);
    if (!model)
        return 0;
    model->models = (DesignModel *)(model + 1);
    model->parts = (DesignPart *)(model->models + model->modelCount);
    model->markers = (DesignMarker *)(model->parts + model->partCount);
    return model;
}

void DesignData_Free(void *data)
{
    if (data)
        File_Free(data);
}

int DesignData_GetModelCount(DesignData *designData)
{
    if (designData)
        return designData->modelCount;
    return 0;
}

int DesignData_GetPartCount(DesignData *designData)
{
    if (designData)
        return designData->partCount;
    return 0;
}

int DesignData_GetMarkerCount(DesignData *designData)
{
    if (designData)
        return designData->markerCount;
    return 0;
}

DesignModel *DesignData_GetModel(DesignData *designData, int index)
{
    if (index < designData->modelCount)
        return &designData->models[index];
    return 0;
}

int DesignData_GetModelInstances(DesignData *designData, int index)
{
    if (index < designData->modelCount)
        return designData->models[index].instances;
    return 0;
}

short DesignData_GetModelFlags(DesignData *designData, int index)
{
    if (index < designData->modelCount)
        return designData->models[index].flags;
    return 0;
}

DesignPart *DesignData_GetPart(DesignData *designData, int index)
{
    if (index < designData->partCount)
        return &designData->parts[index];
    return 0;
}

DesignMarker *DesignData_GetMarker(DesignData *designData, int index)
{
    if (index < designData->markerCount)
        return &designData->markers[index];
    return 0;
}

DesignMarker *DesignData_FindStartMarker(DesignData *designData, int id)
{
    int i;
    for (i = 0; i < designData->markerCount; i++) {
        if ((designData->markers[i].flags & DESIGN_MARKER_START) && designData->markers[i].id == id)
            return &designData->markers[i];
    }
    return 0;
}

DesignMarker *DesignData_FindMarker(DesignData *designData, int id)
{
    int i;
    for (i = 0; i < designData->markerCount; i++) {
        if (!(designData->markers[i].flags & DESIGN_MARKER_START) && (short)(designData->markers[i].id & 0xFFFF) == id)
            return &designData->markers[i];
    }
    return 0;
}

DesignMarker *DesignData_FindScriptMarker(DesignData *designData, int id)
{
    int i;
    for (i = 0; i < designData->markerCount; i++) {
        if (designData->markers[i].script != -1 && !(designData->markers[i].flags & DESIGN_MARKER_START) &&
            id == (short)(designData->markers[i].script & 0xFFFF))
            return &designData->markers[i];
    }
    return 0;
}

DesignMarker *DesignData_FindMarkerByData(DesignData *designData, int id)
{
    int i;
    for (i = 0; i < designData->markerCount; i++) {
        if (!(designData->markers[i].flags & DESIGN_MARKER_START) && (designData->markers[i].id >> 16) == id)
            return &designData->markers[i];
    }
    return 0;
}
