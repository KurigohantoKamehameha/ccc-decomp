#ifndef GAME_CHARA_VIEWER_FUNCS_H
#define GAME_CHARA_VIEWER_FUNCS_H

typedef struct CharaViewer CharaViewer;

#ifdef __cplusplus
extern "C" {
#endif
CharaViewer *CharaViewer_Ctor(CharaViewer *charaViewer);
void CharaViewer_Draw(CharaViewer *charaViewer);
void CharaViewer_Dtor(CharaViewer *charaViewer, int flags);
void CharaViewer_SetActive(CharaViewer *charaViewer, unsigned char active);
void CharaViewer_Update(CharaViewer *charaViewer);
#ifdef __cplusplus
}
#endif

#endif
