void* sceVfpuMemcpy(void* dst, const void* src, unsigned int size){
 unsigned char* d = dst; const unsigned char* s = src;
 if (size != 0) {
  while ((int)d & 0x3F) { *d++ = *s++; size--; if (size == 0) goto end; }
  if (size == 0) goto end;
  register unsigned int base __asm__("$9") = 0x40000000;
  {
  if (size < 0x40) goto tail;
  {
   char* uncached; register unsigned int offset __asm__("$8") = (unsigned int)s & 0xF;
   register unsigned int four __asm__("$2"); __asm__("li %0, 4" : "=r"(four));
   __asm__ volatile("ins %0, %2, 0, 29" : "=r"(uncached) : "0"(base), "r"(d));
   if (offset == four) goto offset_4;
   if (offset < 5) { if (offset == 0) goto offset_0; goto offset_other; } if (offset == 8) goto offset_8; if (offset == 12) goto offset_12; goto offset_other;
   {
offset_other: if (((int)d ^ (int)s) & ~0x3F) { __asm__("" : : "r"(base)); __asm__ volatile(
  ".set push\n.set noreorder\n"
  "1:\n"
  "cache 0x19, 0(%0)\n"
  "addiu %0, %0, 0x40\n"
  "addiu %2, %2, -0x40\n"
  "2:\n"
  "lwr $8, 0x0(%1)\n"
  "lwl $8, 0x3(%1)\n"
  "mtv $8, S000\n"
  "lwr $8, 0x4(%1)\n"
  "lwl $8, 0x7(%1)\n"
  "mtv $8, S001\n"
  "lwr $8, 0x8(%1)\n"
  "lwl $8, 0xB(%1)\n"
  "mtv $8, S002\n"
  "lwr $8, 0xC(%1)\n"
  "lwl $8, 0xF(%1)\n"
  "mtv $8, S003\n"
  "addiu %1, %1, 0x10\n"
  "sync\n"
  "sv.q C000, 0(%3), wb\n"
  "addiu %3, %3, 0x10\n"
  "andi $8, %3, 0x3F\n"
  "bnez $8, 2b\n"
  "vsync2\n"
  "srl $8, %2, 6\n"
  "bnez $8, 1b\n"
  "nop\n"
  "vflush\n"
  "vsync2\n"
  ".set pop\n"
  : "=r"(d), "=r"(s), "=r"(size), "=r"(uncached) : "0"(d), "1"(s), "2"(size), "3"(uncached) : "$3", "$8", "$9", "memory");
 } else { __asm__ volatile(
  ".set push\n.set noreorder\n"
  "1:\n"
  "lwr $8, 0(%1)\n"
  "lwl $8, 3(%1)\n"
  "addiu %1, %1, 4\n"
  "sw $8, 0(%0)\n"
  "addiu %2, %2, -4\n"
  "srl $8, %2, 2\n"
  "bnez $8, 1b\n"
  "addiu %0, %0, 4\n"
  ".set pop\n"
  : "=r"(d), "=r"(s), "=r"(size), "=r"(uncached) : "0"(d), "1"(s), "2"(size), "3"(uncached) : "$3", "$8", "$9", "memory");
 } goto check;
offset_0: __asm__ volatile(
  ".set push\n.set noreorder\n"
  "srl $8, %2, 7\n"
  "beqz $8, 2f\n"
  "nop\n"
  "1:\n"
  "lv.q C000, 0x0(%1)\n"
  "lv.q C010, 0x10(%1)\n"
  "lv.q C020, 0x20(%1)\n"
  "lv.q C030, 0x30(%1)\n"
  "lv.q C100, 0x40(%1)\n"
  "lv.q C110, 0x50(%1)\n"
  "lv.q C120, 0x60(%1)\n"
  "lv.q C130, 0x70(%1)\n"
  "cache 0x19, 0(%0)\n"
  "sync\n"
  "sv.q C000, 0x0(%3), wb\n"
  "sv.q C010, 0x10(%3), wb\n"
  "sv.q C020, 0x20(%3), wb\n"
  "sv.q C030, 0x30(%3), wb\n"
  "cache 0x19, 0x40(%0)\n"
  "sv.q C100, 0x40(%3), wb\n"
  "sv.q C110, 0x50(%3), wb\n"
  "sv.q C120, 0x60(%3), wb\n"
  "sv.q C130, 0x70(%3), wb\n"
  "addiu %0, %0, 0x80\n"
  "addiu %1, %1, 0x80\n"
  "addiu %3, %3, 0x80\n"
  "addiu %2, %2, -0x80\n"
  "srl $8, %2, 7\n"
  "bnez $8, 1b\n"
  "vsync2\n"
  "srl $8, %2, 6\n"
  "beqz $8, 3f\n"
  "nop\n"
  "2:\n"
  "lv.q C000, 0x0(%1)\n"
  "lv.q C010, 0x10(%1)\n"
  "lv.q C020, 0x20(%1)\n"
  "lv.q C030, 0x30(%1)\n"
  "cache 0x19, 0(%0)\n"
  "addiu %0, %0, 0x40\n"
  "addiu %1, %1, 0x40\n"
  "addiu %2, %2, -0x40\n"
  "sync\n"
  "sv.q C000, 0x0(%3), wb\n"
  "sv.q C010, 0x10(%3), wb\n"
  "sv.q C020, 0x20(%3), wb\n"
  "sv.q C030, 0x30(%3), wb\n"
  "3:\n"
  "vflush\n"
  "vsync2\n"
  ".set pop\n"
  : "=r"(d), "=r"(s), "=r"(size), "=r"(uncached) : "0"(d), "1"(s), "2"(size), "3"(uncached) : "$3", "$8", "$9", "memory");
 goto check;
offset_12: __asm__ volatile(
  ".set push\n.set noreorder\n"
  "1:\n"
  "lv.s S000, 0(%1)\n"
  "lv.q C100, 0x4(%1)\n"
  "lv.q C110, 0x14(%1)\n"
  "lv.q C120, 0x24(%1)\n"
  "lv.q C130, 0x34(%1)\n"
  "cache 0x19, 0(%0)\n"
  "vmmov.t E001, E100\n"
  "vmov.t R010, R103\n"
  "vmov.t C031, C130\n"
  "addiu %0, %0, 0x40\n"
  "addiu %1, %1, 0x40\n"
  "addiu %2, %2, -0x40\n"
  "srl $8, %2, 6\n"
  "sync\n"
  "sv.q C000, 0x0(%3), wb\n"
  "sv.q C010, 0x10(%3), wb\n"
  "sv.q C020, 0x20(%3), wb\n"
  "sv.q C030, 0x30(%3), wb\n"
  "addiu %3, %3, 0x40\n"
  "bnez $8, 1b\n"
  "vsync2\n"
  "vflush\n"
  "vsync2\n"
  ".set pop\n"
  : "=r"(d), "=r"(s), "=r"(size), "=r"(uncached) : "0"(d), "1"(s), "2"(size), "3"(uncached) : "$3", "$8", "$9", "memory");
 goto check;
offset_8: __asm__ volatile(
  ".set push\n.set noreorder\n"
  "1:\n"
  "lv.s S000, 0(%1)\n"
  "lv.s S001, 4(%1)\n"
  "lv.q C100, 0x8(%1)\n"
  "lv.q C110, 0x18(%1)\n"
  "lv.q C120, 0x28(%1)\n"
  "lv.q C130, 0x38(%1)\n"
  "cache 0x19, 0(%0)\n"
  "vmmov.p E002, E100\n"
  "vmov.p C010, C102\n"
  "vmov.p C020, C112\n"
  "vmov.p C022, C120\n"
  "vmov.p C030, C122\n"
  "vmov.p C032, C130\n"
  "addiu %0, %0, 0x40\n"
  "addiu %1, %1, 0x40\n"
  "addiu %2, %2, -0x40\n"
  "srl $8, %2, 6\n"
  "sync\n"
  "sv.q C000, 0x0(%3), wb\n"
  "sv.q C010, 0x10(%3), wb\n"
  "sv.q C020, 0x20(%3), wb\n"
  "sv.q C030, 0x30(%3), wb\n"
  "addiu %3, %3, 0x40\n"
  "bnez $8, 1b\n"
  "vsync2\n"
  "vflush\n"
  "vsync2\n"
  ".set pop\n"
  : "=r"(d), "=r"(s), "=r"(size), "=r"(uncached) : "0"(d), "1"(s), "2"(size), "3"(uncached) : "$3", "$8", "$9", "memory");
 goto check;
   }
   goto check;
offset_4:
__asm__ volatile(
  ".set push\n.set noreorder\n"
  "1:\n"
  "addiu %2, %2, -0x40\n"
  "lv.q C100, -4(%1)\n"
  "lv.q C110, 0xC(%1)\n"
  "lv.q C120, 0x1C(%1)\n"
  "lv.q C130, 0x2C(%1)\n"
  "lv.s S033, 0x3C(%1)\n"
  "cache 0x19, 0(%0)\n"
  "vmmov.t E000, E101\n"
  "vmov.t R003, R110\n"
  "vmov.t C030, C131\n"
  "addiu %0, %0, 0x40\n"
  "addiu %1, %1, 0x40\n"
  "srl $8, %2, 6\n"
  "sync\n"
  "sv.q C000, 0x0(%3), wb\n"
  "sv.q C010, 0x10(%3), wb\n"
  "sv.q C020, 0x20(%3), wb\n"
  "sv.q C030, 0x30(%3), wb\n"
  "addiu %3, %3, 0x40\n"
  "bnez $8, 1b\n"
  "vsync2\n"
  "vflush\n"
  "vsync2\n"
  ".set pop\n"
  : "=r"(d), "=r"(s), "=r"(size), "=r"(uncached) : "0"(d), "1"(s), "2"(size), "3"(uncached) : "$3", "$8", "$9", "memory");
check:
   if (size == 0) goto end;
  }
  }
tail:
  do { *d++ = *s++; size--; } while (size != 0);
  __asm__ volatile("" : : "r"(base));
 }
end:
 return dst; }
