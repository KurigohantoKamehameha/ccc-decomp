#include "game/chara_viewer.h"

extern "C" void CharaViewer_SetActive(CharaViewer *s, unsigned char x)
{
    s->active = x;
}
