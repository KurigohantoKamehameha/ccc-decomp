extern "C" int Mob_DrawParts(void *, int, int);

extern "C" int Mob_Draw(void *p)
{
    return Mob_DrawParts(p, -1, 0);
}
