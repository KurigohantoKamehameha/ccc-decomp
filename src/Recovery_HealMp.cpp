struct Actor;
extern "C" {
int Random_Range(unsigned char, int, int);
void Chara_AddMp(void *, int);

int Recovery_HealMp(Actor *unused, Actor *state, int a, int b, unsigned char random)
{
    float scaled = (float)((int)((unsigned)b * (unsigned)a)) / 100.0f;
    int factor = Random_Range(random, 240, 271);
    int result = (int)((scaled * (float)factor) * (1.0f / 256.0f));
    if (result > 0)
        Chara_AddMp(state, result);
    return result;
}
}
