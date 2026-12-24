void* Vfpu_Mat4InverseRigid(void* a0, void* a1){
 __asm__ volatile(
  ".set push\n.set noreorder\n"
  "lv.q       C100, 0x0($5)\n"
  "lv.q       C110, 0x10($5)\n"
  "lv.q       C120, 0x20($5)\n"
  "lv.q       C000, 0x30($5)\n"
  "vzero.t    C130\n"
  "vtfm3.t    C010, M100, C000\n"
  "sv.q       R100, 0x0($4)\n"
  "sv.q       R101, 0x10($4)\n"
  "vneg.t     C000, C010\n"
  "sv.q       R102, 0x20($4)\n"
  "sv.q       C000, 0x30($4)\n"
  ".set pop\n"
  : : : "memory");
 return a0; }
