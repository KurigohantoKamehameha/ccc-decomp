extern "C" {
int Sound_PlaySeIndex(int, int, int, int, int, int);
void Sound_UpdateSePos(int, int, int, float, float, float, float);

int Sound_PlaySeAtPos(int snd, int id, void *c, float a, float b, float d, float e)
{
    int h = Sound_PlaySeIndex(snd, id, 0, 0, 0x7F, 0x40);
    if (h)
        Sound_UpdateSePos(snd, h, (int)c, a, b, d, e);
    return h;
}
}
