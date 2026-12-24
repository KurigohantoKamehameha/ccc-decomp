#ifndef GAME_CHARA_VIEWER_FUNCS_H
#define GAME_CHARA_VIEWER_FUNCS_H

struct CharaViewer;

extern "C" {
CharaViewer *CharaViewer_Ctor(CharaViewer *charaViewer);
void CharaViewer_Draw(CharaViewer *charaViewer);
void CharaViewer_Dtor(CharaViewer *charaViewer, int f);
void CharaViewer_SetActive(CharaViewer *charaViewer, unsigned char x);
void CharaViewer_Update(CharaViewer *charaViewer);
}

#endif
