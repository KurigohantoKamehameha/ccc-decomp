#include "game/funcs.h"
#include "game/protos.h"
#include "game/title_screen.h"
extern "C" {

struct Vertex {
    float u, v;
    unsigned int color;
    float x, y, z;
};



extern void *memset(void *, int, unsigned int);

void Title_DrawFade(Title *fade)
{
    if (fade->fadeFrames) {
        Vertex vertices[4];
        memset(vertices, 0, sizeof(vertices));
        vertices[0].x = 0.0f;
        vertices[0].y = 0.0f;
        vertices[1].x = 480.0f;
        vertices[1].y = 0.0f;
        vertices[2].x = 0.0f;
        vertices[2].y = 272.0f;
        vertices[3].x = 480.0f;
        vertices[3].y = 272.0f;
        int start = fade->fadeFrom;
        float baseline = (float)start;
        float ratio = (float)(fade->fadeTo - start) / (float)fade->fadeFrames;
        float elapsed = (float)fade->fadeFrame;
        float delta = ratio;
        delta *= elapsed;
        float alpha = baseline + delta;
        int i = 0;
        unsigned int color = (unsigned int)(unsigned char)(int)alpha << 24;
        do {
            vertices[i].color = color;
            vertices[i].z = 0.0f;
        } while (++i < 4);
        Gfx_DrawPoly(vertices, 0, 0, -1, 0, 6, 0.0f, 0.0f);
    }
}

}
