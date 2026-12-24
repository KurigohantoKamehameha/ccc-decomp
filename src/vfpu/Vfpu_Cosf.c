float Vfpu_Cosf(float f12){ float r;
 __asm__ volatile(
  "lv.s       S000, %1\n"
  "vcst.s     S001, VFPU_2_PI\n"
  "vmul.s     S000, S000, S001\n"
  "vcos.s     S000, S000\n"
  "sv.s       S000, %0\n"
  : "=m"(r) : "m"(f12) : "memory");
 return r; }
