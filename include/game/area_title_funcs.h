#ifndef GAME_AREA_TITLE_FUNCS_H
#define GAME_AREA_TITLE_FUNCS_H

typedef struct AreaTitle AreaTitle;

#ifdef __cplusplus
extern "C" {
#endif
void AreaTitle_Close(void);
void *AreaTitle_Ctor(void *arg0, int arg1);
void AreaTitle_Draw(AreaTitle *areaTitle);
void AreaTitle_Dtor(AreaTitle *areaTitle, int f);
int AreaTitle_Get(void);
void AreaTitle_Update(AreaTitle *areaTitle);
#ifdef __cplusplus
bool AreaTitle_Open(int a);
}
#endif

#endif
