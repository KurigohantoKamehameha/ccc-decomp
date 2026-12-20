extern "C" int Layout_Update(int, int, int, int);
extern "C" int MenuIndicator_Update(int a, int b, int c, int d){ return Layout_Update(a, b, c, d); }
