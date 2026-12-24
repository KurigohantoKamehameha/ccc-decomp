#include "game/vec.h"
#include "game/color.h"
struct Vec4View : Vec4 {
    float &operator[](int i) { return (&x)[i]; }
};





struct Material;
extern Rgba D_08AEFEE0;
extern "C" Rgba ColorAnim_GetColor(Material *m, Vec4View *t)
{
    Vec4View c;
    if (t) {
        c[0] = ((unsigned char *)m)[0x20] * ((float *)m)[4] * (*t)[0];
        c[1] = ((unsigned char *)m)[0x21] * ((float *)m)[5] * (*t)[1];
        c[2] = ((unsigned char *)m)[0x22] * ((float *)m)[6] * (*t)[2];
        c[3] = ((unsigned char *)m)[0x23] * ((float *)m)[7] * (*t)[3];
    } else {
        c[0] = ((unsigned char *)m)[0x20] * ((float *)m)[4];
        c[1] = ((unsigned char *)m)[0x21] * ((float *)m)[5];
        c[2] = ((unsigned char *)m)[0x22] * ((float *)m)[6];
        c[3] = ((unsigned char *)m)[0x23] * ((float *)m)[7];
    }
    c[0] = c[0] >= 0.0f ? (c[0] <= 255.0f ? c[0] : 255.0f) : 0.0f;
    c[1] = c[1] >= 0.0f ? (c[1] <= 255.0f ? c[1] : 255.0f) : 0.0f;
    c[2] = c[2] >= 0.0f ? (c[2] <= 255.0f ? c[2] : 255.0f) : 0.0f;
    c[3] = c[3] >= 0.0f ? (c[3] <= 255.0f ? c[3] : 255.0f) : 0.0f;
    D_08AEFEE0.r = (int)c[0];
    D_08AEFEE0.g = (int)c[1];
    D_08AEFEE0.b = (int)c[2];
    D_08AEFEE0.a = (int)c[3];
    return D_08AEFEE0;
}
