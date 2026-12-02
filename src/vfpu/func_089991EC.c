float func_089991EC(float f12){ float r;
 __asm__ volatile(
  "lv.s       S000, %1\n"
  "vabs.s     S000, S000\n"
  "sv.s       S000, %0\n"
  : "=m"(r) : "m"(f12) : "memory");
 return r; }
