#include "game/chara_viewer.h"

extern "C" void CharaViewer_SetActive(CharaViewer *charaViewer, unsigned char x)
{
    charaViewer->active = x;
}
