/* 0x08998A2C — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
void* func_08998A2C(void* a0, void* a1, float f12){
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
