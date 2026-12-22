void* sceVfpuMatrix2RotZ(void* a0, void* a1, float angle){ register void* r __asm__("$2") = a0; float value = angle;
 __asm__ volatile(
  ".set push\n.set noreorder\n.set noat\n"
  "lv.s S100, %0\n"
  "vcst.s S101, VFPU_2_PI\n"
  "vmul.s S100, S100, S101\n"
  "vrot.p C000, S100, [C,S]\n"
  "vrot.p C010, S100, [-S,C]\n"
  "beql $5, $0, 1f\n"
  "vmmov.p E200, E000\n"
  "lv.s S100, 0x0($5)\n"
  "lv.s S101, 0x4($5)\n"
  "lv.s S110, 0x8($5)\n"
  "lv.s S111, 0xC($5)\n"
  "vmmul.p E200, E100, E000\n"
  "1:\n"
  "sv.s S200, 0x0($4)\n"
  "sv.s S201, 0x4($4)\n"
  "sv.s S210, 0x8($4)\n"
  "sv.s S211, 0xC($4)\n"
  ".set pop\n"
  :  : "m"(value) : "memory");
 return r; }
