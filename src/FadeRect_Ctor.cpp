#include "game/fade_rect.h"

extern "C" {


FadeRect *FadeRect_Ctor(FadeRect *t, int a, int b, int c, int d){ t->left = 0.0f; t->top = 0.0f; t->right = 480.0f; t->bottom = 272.0f; t->frame = 0; t->duration = b; t->flags = 0; t->layer = c; t->priority = d; t->color = 0; t->baseColor = a; return t; }

}
