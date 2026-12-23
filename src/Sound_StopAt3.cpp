extern "C" unsigned char D_08ADFB72[];
extern "C" int D_08ADFB88[];
extern "C" int At3_IsPlaying(int);
extern "C" void Sound_StopAt3(int i){ if (At3_IsPlaying(i)) { D_08ADFB72[i] = 1; D_08ADFB88[i] = 0; } }
