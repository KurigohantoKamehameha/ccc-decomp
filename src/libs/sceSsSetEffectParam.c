struct EffectParam { unsigned flags; int type, delay, feedback, left, right, dry, wet; };
extern int D_08A2C490;
extern int sceSasSetEffectType(int);
extern int sceSasRevParam(int, int);
extern int sceSasRevEVOL(int, int);
extern int sceSasRevVON(int, int);

int sceSsSetEffectParam(struct EffectParam *param)
{
    int result;
    if (D_08A2C490 == -1)
        return 0x80450001;
    if (param->flags & 1) {
        result = sceSasSetEffectType(param->type);
        if (result != 0)
            return result;
    }
    if (param->flags & 2) {
        result = sceSasRevParam(param->delay, param->feedback);
        if (result != 0)
            return result;
    }
    if (param->flags & 4) {
        result = sceSasRevEVOL(param->left, param->right);
        if (result != 0)
            return result;
    }
    if (param->flags & 8) {
        result = sceSasRevVON(param->dry, param->wet);
        if (result != 0)
            return result;
    }
    return 0;
}
