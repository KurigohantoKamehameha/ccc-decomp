struct Model { int flags; char p4[0x140]; unsigned char alpha; };
struct Actor { char p00[0x3F0]; Model model; char p538[0x1670]; int on, mode, from, to; float time, len; };
extern "C" { void sceGuFog(float, float, unsigned int); void sceGuEnable(int); void func_088FE990(Model *, float, float, unsigned int); void func_088FDA80(Model *, int); }
extern "C" void func_0880E1F0(Actor *a)
{
    float near = 0.0f, far = 1000.0f;
    if (a->on <= 0)
        return;
    int al = 255, b = al, g = al, zzr = al;
    float len = a->len, time = a->time;
    int from = a->from, to = a->to;
    float t = 255.0f / len * time;
    switch (a->mode)
    {
    case 0:
        {
            near = 255.0f;
            far = near - 255.0f;
            zzr = (int)((unsigned)(from >> 0 & 0xFF) + (int)((to >> 0 & 0xFF) - (unsigned)(from >> 0 & 0xFF)) / len * time);
            g = (int)((unsigned)(from >> 8 & 0xFF) + (int)((to >> 8 & 0xFF) - (unsigned)(from >> 8 & 0xFF)) / len * time);
            b = (int)((unsigned)(from >> 16 & 0xFF) + (int)((to >> 16 & 0xFF) - (unsigned)(from >> 16 & 0xFF)) / len * time);
            al = (int)((unsigned)(from >> 24 & 0xFF) + (int)((to >> 24 & 0xFF) - (unsigned)(from >> 24 & 0xFF)) / len * time);
            break;
        }
    case 1:
        near = 255.0f - t;
        far = near - 255.0f;
        zzr = from & 0xFF;
        g = from >> 8 & 0xFF;
        b = from >> 16 & 0xFF;
        al = (int)((unsigned)(from >> 24 & 0xFF) + (int)((to >> 24 & 0xFF) - (unsigned)(from >> 24 & 0xFF)) / len * time);
        break;
    case 2:
        b = 255;
        g = 255;
        zzr = 255;
        al = (int)((unsigned)(from >> 24 & 0xFF) + (int)((to >> 24 & 0xFF) - (unsigned)(from >> 24 & 0xFF)) / len * time);
        break;
    case 3:
        {
            float lum = (float)((to & 0xFF) + (to >> 8 & 0xFF) + (to >> 16 & 0xFF)) / 3.0f / 255.0f * 255.0f;
            near = -((255.0f - lum) / len * time);
            far = near + 255.0f;
            from = (to >> 24 & 0xFF) < 255 ? -1 : 0xFFFFFF;
            zzr = (int)((unsigned)(from >> 0 & 0xFF) + (int)((to >> 0 & 0xFF) - (unsigned)(from >> 0 & 0xFF)) / len * time);
            g = (int)((unsigned)(from >> 8 & 0xFF) + (int)((to >> 8 & 0xFF) - (unsigned)(from >> 8 & 0xFF)) / len * time);
            b = (int)((unsigned)(from >> 16 & 0xFF) + (int)((to >> 16 & 0xFF) - (unsigned)(from >> 16 & 0xFF)) / len * time);
            al = (int)((unsigned)(from >> 24 & 0xFF) + (int)((to >> 24 & 0xFF) - (unsigned)(from >> 24 & 0xFF)) / len * time);
            break;
        }
    case 4:
        near = -t;
        far = near + 255.0f;
        zzr = to & 0xFF;
        g = to >> 8 & 0xFF;
        b = to >> 16 & 0xFF;
        al = (int)((unsigned)(from >> 24 & 0xFF) + (int)((to >> 24 & 0xFF) - (unsigned)(from >> 24 & 0xFF)) / len * time);
        break;
    }
    int color = (b << 16) | (g << 8) | zzr;
    sceGuFog(near, far, color);
    sceGuEnable(7);
    a->model.flags |= 0x40;
    a->model.alpha = (int)((float)al / 255.0f * 255.0f);
    func_088FE990(&a->model, near, far, color);
    func_088FDA80(&a->model, 0x10000);
}
