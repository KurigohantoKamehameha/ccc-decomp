void* Vfpu_Vec4Scale(void* a0, void* a1, float f12){
 __asm__ volatile(
  ".set push\n.set noreorder\n"
  "mfc1 $8, $f12\n"
  "mtv        $8, S010\n"
  "lv.q       C000, 0x0($5)\n"
  "vscl.q     C000, C000, S010\n"
  "sv.q       C000, 0x0($4)\n"
  ".set pop\n"
  : : : "memory");
 return a0; }
