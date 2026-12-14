b start

.org 56
.ascii "ARM\x64"

.org 64

start:
    ldr x1, =0x801000000
    mov sp, x1

    ldr x1, = vectors
    msr vbar_el1, x1
    isb

    bl kmain

    nothing:
        b nothing

.balign 2048
vectors:
    .org vectors + 0x200
    b kernel_crashed
    .org vectors + 0x400
    stp x0, x1, [sp, -16]!
    stp x2, x3, [sp, -16]!
    stp x4, x5, [sp, -16]!
    stp x6, x7, [sp, -16]!
    stp x8, x9, [sp, -16]!
    stp x10, x11, [sp, -16]!
    stp x12, x13, [sp, -16]!
    stp x14, x15, [sp, -16]!
    stp x16, x17, [sp, -16]!
    stp x18, x30, [sp, -16]!
    mov x0, x8
    bl program_crashed
    ldp x18, x30, [sp], 16
    ldp x16, x17, [sp], 16
    ldp x14, x15, [sp], 16
    ldp x12, x13, [sp], 16
    ldp x10, x11, [sp], 16
    ldp x8, x9, [sp], 16
    ldp x6, x7, [sp], 16
    ldp x4, x5, [sp], 16
    ldp x2, x3, [sp], 16
    ldp x0, x1, [sp], 16
    eret