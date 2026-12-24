#ifndef GAME_AREA_TITLE_FUNCS_H
#define GAME_AREA_TITLE_FUNCS_H

struct AreaTitle;

extern "C" {
void AreaTitle_Close(void);
void *AreaTitle_Ctor(void *arg0, int arg1);
void AreaTitle_Draw(AreaTitle *areaTitle);
void AreaTitle_Dtor(AreaTitle *areaTitle, int f);
int AreaTitle_Get(void);
bool AreaTitle_Open(int a);
void AreaTitle_Update(AreaTitle *areaTitle);
}

#endif
