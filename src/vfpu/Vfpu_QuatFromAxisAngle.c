void* Vfpu_QuatFromAxisAngle(void* a0, void* a1, float f12){
 __asm__ volatile(
  ".set push\n.set noreorder\n"
  "lv.q       C000, 0x0($5)\n"
  "mfc1 $8, $f12\n"
  "vdot.t     S010, C000, C000\n"
  "vcst.s     S020, VFPU_1_PI\n"
  "mtv        $8, S021\n"
  "vmul.s     S020, S020, S021\n"
  "vcos.s     S003, S020\n"
  "vsin.s     S020, S020\n"
  "vrsq.s     S010, S010\n"
  "vmul.s     S010, S010, S020\n"
  "vscl.t     C000, C000, S010\n"
  "sv.q       C000, 0x0($4)\n"
  ".set pop\n"
  : : : "memory");
 return a0; }
