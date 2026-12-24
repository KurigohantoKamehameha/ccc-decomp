#ifdef __cplusplus
extern "C" {
#endif
int Palette_GetColorCount(int);
int Palette_ColorToSepia(int, int, int, int);

void Palette_ToSepia(int arg0, int arg1, int arg2)
{
    int temp_v0;
    int var_s3;

    temp_v0 = Palette_GetColorCount(arg0);
    var_s3 = 0;
    if (var_s3 < temp_v0) {
        do {
            Palette_ColorToSepia(arg0, arg1, arg2, var_s3);
            var_s3 += 1;
        } while (var_s3 < temp_v0);
    }
}

#ifdef __cplusplus
}
#endif
