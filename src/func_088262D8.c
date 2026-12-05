int func_08825CC4(unsigned char, int, int);
void func_088272C4(void *, int);
int func_088262D8(void *unused, void *state, int a, int b, unsigned char random)
{
    float scaled = (float)((int)((unsigned)b * (unsigned)a)) / 100.0f;
    int factor = func_08825CC4(random, 240, 271);
    int result = (int)((scaled * (float)factor) * (1.0f / 256.0f));
    if (result > 0) func_088272C4(state, result);
    return result;
}
