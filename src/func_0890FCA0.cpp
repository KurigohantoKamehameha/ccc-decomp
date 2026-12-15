extern "C" float func_0890FD4C(float, float, float);
extern "C" float func_0890FAC0(float);
extern "C" float func_089895A4(float);
extern "C" float func_0890FCA0(float x, float y, float z)
{
    float l = func_0890FD4C(x, y, z);
    if (l == 0.0f) return 0.0f;
    float c = y / l;
    if (c >= 1.0f) c = 1.0f;
    else if (c <= -1.0f) c = -1.0f;
    return func_0890FAC0(func_089895A4(-c));
}
