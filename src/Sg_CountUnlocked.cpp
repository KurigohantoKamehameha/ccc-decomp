struct Sg;
#ifdef __cplusplus
extern "C" {
#endif
int Sg_IsUnlocked(int, int);

int Sg_CountUnlocked(Sg *state)
{
    int var_s1;
    int var_s2;

    var_s2 = 0;
    var_s1 = 0;
    do {
        if (Sg_IsUnlocked((int)state, var_s1) != 0) {
            var_s2 += 1;
        }
        var_s1 += 1;
    } while (var_s1 < 9);
    return var_s2;
}

#ifdef __cplusplus
}
#endif
