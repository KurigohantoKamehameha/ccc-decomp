extern "C" int Osioki_UpdateOpen(int, int, int, int);
extern "C" int Osioki_UpdateOpenCallback(int a, int b, int c, int d){ return Osioki_UpdateOpen(a, b, c, d); }
