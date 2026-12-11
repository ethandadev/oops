b start

.org 56

.ascii "ARM\x64"

.org 64

start:
    ldr x2, =0x201000000
    adr x3, message

    loop:
        ldrb w1, [x3]
        cbz w1, nothing
        strb w1, [x2]
        add x3, x3, #1
        b loop
    

nothing:
    b nothing

message:
    .asciz "Hi, I am ethandadev"