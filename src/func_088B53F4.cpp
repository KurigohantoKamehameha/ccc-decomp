extern "C" {

struct Vertex {
    float u, v;
    unsigned int color;
    float x, y, z;
};

struct Fade {
    char pad00[0x98];
    int frame;
    int duration;
    int startAlpha;
    int endAlpha;
};

extern void *memset(void *, int, unsigned int);
extern void func_088E790C(Vertex *, void *, void *, int, void *, int, float, float);

void func_088B53F4(Fade *fade)
{
    if (fade->duration) {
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
        int start = fade->startAlpha;
        float baseline = (float)start;
        float ratio = (float)(fade->endAlpha - start) / (float)fade->duration;
        float elapsed = (float)fade->frame;
        float delta = ratio;
        delta *= elapsed;
        float alpha = baseline + delta;
        int i = 0;
        unsigned int color = (unsigned int)(unsigned char)(int)alpha << 24;
        do {
            vertices[i].color = color;
            vertices[i].z = 0.0f;
        } while (++i < 4);
        func_088E790C(vertices, 0, 0, -1, 0, 6, 0.0f, 0.0f);
    }
}

}
