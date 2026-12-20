extern "C" int Layout_Draw(int, int, int, int);
extern "C" int MenuIndicator_Draw(int a, int b, int c, int d){ return Layout_Draw(a, b, c, d); }
