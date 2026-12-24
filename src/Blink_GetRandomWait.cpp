struct Actor;
extern "C" {
int rand(void);

static inline unsigned short NextRandom(void)
{
    unsigned int seed = rand() * 0x343FD + 0x269EC3;
    return (seed >> 16) & 0x7FFF;
}

int Blink_GetRandomWait(Actor *actor)
{
    return NextRandom() % 30 + 90;
}
}
