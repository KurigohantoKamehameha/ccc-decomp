/* sceGuDrawArray entry hook (0x08996ABC). Entry words replaced with: j ccc43_draw_tramp ; nop */
    .set noreorder
    .set noat
    .text
    .globl ccc43_draw_tramp
ccc43_draw_tramp:
    addiu $sp, $sp, -32
    sw    $ra, 0($sp)
    sw    $a0, 4($sp)
    sw    $a1, 8($sp)
    sw    $a2, 12($sp)
    sw    $a3, 16($sp)
    jal   ccc43_draw          /* EABI: prim, vtype, count, indices, verts($t0) */
    sw    $t0, 20($sp)
    lw    $ra, 0($sp)
    lw    $a0, 4($sp)
    lw    $a1, 8($sp)
    lw    $a2, 12($sp)
    lw    $a3, 16($sp)
    move  $t0, $v0
    addiu $sp, $sp, 32
    /* displaced original instructions */
    andi  $t4, $a0, 0x7
    .word 0x7CEA1E00          /* ext $t2, $a3, 24, 4 */
    j     0x08996AC4
    nop
