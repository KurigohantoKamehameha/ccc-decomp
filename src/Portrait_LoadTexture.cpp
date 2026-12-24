extern "C" int TexBank_Load(int, int, int, int, int);

extern "C" int Portrait_LoadTexture(int p0, int p1, int p2, int p3)
{
    int result = TexBank_Load(p1, p0, (p3 & 0xFF), p3, p0);
    return result;
}
