extern "C" int D_08ADFB7C[];
extern "C" int At3_IsValidChannel(int);
extern "C" int Sound_GetStopTimeAt3(int i){ int r = 0; if (At3_IsValidChannel(i)) r = D_08ADFB7C[i]; return r; }
