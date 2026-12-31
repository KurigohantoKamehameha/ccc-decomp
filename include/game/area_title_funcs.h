#ifndef GAME_AREA_TITLE_FUNCS_H
#define GAME_AREA_TITLE_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"

typedef struct AreaTitle AreaTitle;

#ifdef __cplusplus
extern "C" {
#endif
void AreaTitle_Close(void);
AreaTitle *AreaTitle_Ctor(AreaTitle *title, int index);
void AreaTitle_Draw(AreaTitle *areaTitle);
void AreaTitle_Dtor(AreaTitle *areaTitle, int flags);
Addr AreaTitle_Get(void);
void AreaTitle_Update(AreaTitle *areaTitle);
#ifdef __cplusplus
bool AreaTitle_Open(int area);
}
#endif

#endif
