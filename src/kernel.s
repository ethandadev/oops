b start

.org 56

.ascii "ARM\x64"

.org 64

start:
    ldr x4, =0x801000000
    mov sp, x4
    ldr x1, =0x201000000
    adr x2, message
    bl print
    adr x2, message2
    bl print
    adr x2, message3
    bl print
    adr x2, message4
    bl print
    

nothing:
    b nothing

print:
loop:
    ldrb w3, [x2]
    cbz w3, done
    strb w3, [x1]
    add x2, x2, #1
    b loop

done:
    str x30, [sp, #-16]!
    bl newline
    ldr x30, [sp], #16
    ret

newline:
    mov w4, 10
    strb w4, [x1]
    ret

message:
    .asciz "hey, it's me, it's verity."

message2:
    .asciz "ask me anythinggggg."

message3:
    .asciz "i know, aboutt, a million things."

message4:
    .asciz "i'll do anythinggggg."

