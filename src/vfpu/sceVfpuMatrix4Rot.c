struct Angles { float x, y, z; };
static inline void* RotZ(void* a0, void* a1, float angle){
 __asm__ volatile(
  ".set push\n.set noreorder\n.set noat\n"
  "lv.s S100, %0\n"
  "vcst.s S101, VFPU_2_PI\n"
  "vmul.s S100, S100, S101\n"
  "vrot.q C000, S100, [C,S,0,0]\n"
  "vrot.q C010, S100, [-S,C,0,0]\n"
  "vidt.q C020\n"
  "vidt.q C030\n"
  "beql %2, $0, 1f\n"
  "vmmov.q E200, E000\n"
  "lv.q C100, 0x0(%2)\n"
  "lv.q C110, 0x10(%2)\n"
  "lv.q C120, 0x20(%2)\n"
  "lv.q C130, 0x30(%2)\n"
  "vmmul.q E200, E100, E000\n"
  "1:\n"
  "sv.q C200, 0x0(%1)\n"
  "sv.q C210, 0x10(%1)\n"
  "sv.q C220, 0x20(%1)\n"
  "sv.q C230, 0x30(%1)\n"
  ".set pop\n"
  :  : "m"(angle), "r"(a0), "r"(a1) : "memory");
 return a0; }
static inline void* RotY(void* a0, void* a1, float angle){
 __asm__ volatile(
  ".set push\n.set noreorder\n.set noat\n"
  "lv.s S100, %0\n"
  "vcst.s S101, VFPU_2_PI\n"
  "vmul.s S100, S100, S101\n"
  "vrot.q C000, S100, [C,0,-S,0]\n"
  "vidt.q C010\n"
  "vrot.q C020, S100, [S,0,C,0]\n"
  "vidt.q C030\n"
  "beql %2, $0, 1f\n"
  "vmmov.q E200, E000\n"
  "lv.q C100, 0x0(%2)\n"
  "lv.q C110, 0x10(%2)\n"
  "lv.q C120, 0x20(%2)\n"
  "lv.q C130, 0x30(%2)\n"
  "vmmul.q E200, E100, E000\n"
  "1:\n"
  "sv.q C200, 0x0(%1)\n"
  "sv.q C210, 0x10(%1)\n"
  "sv.q C220, 0x20(%1)\n"
  "sv.q C230, 0x30(%1)\n"
  ".set pop\n"
  :  : "m"(angle), "r"(a0), "r"(a1) : "memory");
 return a0; }
static inline void* RotX(void* a0, void* a1, float angle){
 __asm__ volatile(
  ".set push\n.set noreorder\n.set noat\n"
  "lv.s S100, %0\n"
  "vcst.s S101, VFPU_2_PI\n"
  "vmul.s S100, S100, S101\n"
  "vidt.q C000\n"
  "vrot.q C010, S100, [0,C,S,0]\n"
  "vrot.q C020, S100, [0,-S,C,0]\n"
  "vidt.q C030\n"
  "beql %2, $0, 1f\n"
  "vmmov.q E200, E000\n"
  "lv.q C100, 0x0(%2)\n"
  "lv.q C110, 0x10(%2)\n"
  "lv.q C120, 0x20(%2)\n"
  "lv.q C130, 0x30(%2)\n"
  "vmmul.q E200, E100, E000\n"
  "1:\n"
  "sv.q C200, 0x0(%1)\n"
  "sv.q C210, 0x10(%1)\n"
  "sv.q C220, 0x20(%1)\n"
  "sv.q C230, 0x30(%1)\n"
  ".set pop\n"
  :  : "m"(angle), "r"(a0), "r"(a1) : "memory");
 return a0; }
void* sceVfpuMatrix4Rot(void* a0, void* a1, struct Angles* a2){
 RotZ(a0, a1, a2->z);
 RotY(a0, a0, a2->y);
 RotX(a0, a0, a2->x);
 return a0; }
