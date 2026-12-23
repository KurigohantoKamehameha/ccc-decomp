extern "C" unsigned char D_08ADFB70[];
extern "C" int At3_IsValidChannel(int);
extern "C" int At3_IsPlaying(int i){ if (!At3_IsValidChannel(i)) return 0; return D_08ADFB70[i] != 0; }
