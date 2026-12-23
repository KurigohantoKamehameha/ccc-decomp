struct ServantParameters {
    char pad0[0x6];
    short f6;
    short f8;
    short fA;
    short fC;
    short fE;
    int f10;
    short f14;
    short f16;
    short f18;
    short f1A;
    short f1C;
    short f1E;
    short f20;
    short f22;
    char pad24[0x24];
    int f48;
    int f4C;
    int f50;
    int f54;
    int f58;
    int f5C;
    int f60;
    int f64;
    short f68;
};
void ServantParam_SetLevel(int level, struct ServantParameters *params)
{
    int scaled10;
    int scaled14;
    int levelsAboveOne;

    levelsAboveOne = (int)((unsigned int)level - 1u);
    if (params != 0) {
        if (levelsAboveOne < 0) {
            levelsAboveOne = 0;
        }
        scaled10 = (int) ((float) params->f10 + ((float) ((int)((unsigned int)levelsAboveOne * params->f20)) / 100.0f));
        params->f48 = scaled10;
        scaled14 = (int) ((float) params->f14 + ((float) ((int)((unsigned int)levelsAboveOne * params->f22)) / 100.0f));
        params->f50 = scaled10;
        params->f4C = scaled14;
        params->f54 = scaled14;
        params->f58 = (int) ((float) params->f6 + ((float) ((int)((unsigned int)levelsAboveOne * params->f16)) / 100.0f));
        params->f5C = (int) ((float) params->f8 + ((float) ((int)((unsigned int)levelsAboveOne * params->f18)) / 100.0f));
        params->f60 = (int) ((float) params->fA + ((float) ((int)((unsigned int)levelsAboveOne * params->f1A)) / 100.0f));
        params->f64 = (int) ((float) params->fC + ((float) ((int)((unsigned int)levelsAboveOne * params->f1C)) / 100.0f));
        params->f68 = (short) (int) ((float) params->fE + ((float) ((int)((unsigned int)levelsAboveOne * params->f1E)) / 100.0f));
    }
}
