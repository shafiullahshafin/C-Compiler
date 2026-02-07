.global _main
.align 2
.data
_g_var:
    .long 100
_g_arr:
    .zero 20
.text
_factorial:
    stp x29, x30, [sp, #-16]!
    mov x29, sp
    str w0, [sp, #-16]!
    ldr w0, [x29, #-16]
    str w0, [sp, #-16]!
    mov w0, #1
    ldr w1, [sp], #16
    cmp w1, w0
    cset w0, le
    cmp w0, #0
    b.eq .L0
    mov w0, #1
    mov sp, x29
    ldp x29, x30, [sp], #16
    ret
    b .L1
.L0:
.L1:
    ldr w0, [x29, #-16]
    str w0, [sp, #-16]!
    ldr w0, [x29, #-16]
    str w0, [sp, #-16]!
    mov w0, #1
    ldr w1, [sp], #16
    sub w0, w1, w0
    str w0, [sp, #-16]!
    ldr w0, [sp], #16
    bl _factorial
    ldr w1, [sp], #16
    mul w0, w1, w0
    mov sp, x29
    ldp x29, x30, [sp], #16
    ret
_sum_many:
    stp x29, x30, [sp, #-16]!
    mov x29, sp
    str w0, [sp, #-16]!
    str w1, [sp, #-16]!
    str w2, [sp, #-16]!
    str w3, [sp, #-16]!
    str w4, [sp, #-16]!
    str w5, [sp, #-16]!
    str w6, [sp, #-16]!
    str w7, [sp, #-16]!
    ldr w0, [x29, #-16]
    str w0, [sp, #-16]!
    ldr w0, [x29, #-32]
    ldr w1, [sp], #16
    add w0, w1, w0
    str w0, [sp, #-16]!
    ldr w0, [x29, #-48]
    ldr w1, [sp], #16
    add w0, w1, w0
    str w0, [sp, #-16]!
    ldr w0, [x29, #-64]
    ldr w1, [sp], #16
    add w0, w1, w0
    str w0, [sp, #-16]!
    ldr w0, [x29, #-80]
    ldr w1, [sp], #16
    add w0, w1, w0
    str w0, [sp, #-16]!
    ldr w0, [x29, #-96]
    ldr w1, [sp], #16
    add w0, w1, w0
    str w0, [sp, #-16]!
    ldr w0, [x29, #-112]
    ldr w1, [sp], #16
    add w0, w1, w0
    str w0, [sp, #-16]!
    ldr w0, [x29, #-128]
    ldr w1, [sp], #16
    add w0, w1, w0
    str w0, [sp, #-16]!
    ldr w0, [x29, #16]
    ldr w1, [sp], #16
    add w0, w1, w0
    str w0, [sp, #-16]!
    ldr w0, [x29, #24]
    ldr w1, [sp], #16
    add w0, w1, w0
    mov sp, x29
    ldp x29, x30, [sp], #16
    ret
_main:
    stp x29, x30, [sp, #-16]!
    mov x29, sp
    sub sp, sp, #16
    adrp x1, _g_var@PAGE
    add x1, x1, _g_var@PAGEOFF
    ldr w0, [x1]
    sxtw x0, w0
    str x0, [sp, #0]
    .section __TEXT,__cstring,cstring_literals
L.str2:
    .asciz "Globals: %d\n"
    .text
    adrp x0, L.str2@PAGE
    add x0, x0, L.str2@PAGEOFF
    bl _printf
    add sp, sp, #16
    mov w0, #200
    str w0, [sp, #-16]!
    adrp x1, _g_var@PAGE
    add x1, x1, _g_var@PAGEOFF
    ldr w0, [sp], #16
    str w0, [x1]
    sub sp, sp, #16
    mov w0, #10
    str w0, [sp, #-16]!
    mov w0, #0
    lsl w0, w0, #2
    sxtw x0, w0
    add x1, x29, #-16
    add x1, x1, x0
    ldr w0, [sp], #16
    str w0, [x1]
    mov w0, #20
    str w0, [sp, #-16]!
    mov w0, #1
    lsl w0, w0, #2
    sxtw x0, w0
    add x1, x29, #-16
    add x1, x1, x0
    ldr w0, [sp], #16
    str w0, [x1]
    mov w0, #30
    str w0, [sp, #-16]!
    mov w0, #2
    lsl w0, w0, #2
    sxtw x0, w0
    add x1, x29, #-16
    add x1, x1, x0
    ldr w0, [sp], #16
    str w0, [x1]
    mov w0, #0
    lsl w0, w0, #2
    sxtw x0, w0
    add x1, x29, #-16
    ldr w0, [x1, x0]
    str w0, [sp, #-16]!
    mov w0, #1
    lsl w0, w0, #2
    sxtw x0, w0
    add x1, x29, #-16
    ldr w0, [x1, x0]
    ldr w1, [sp], #16
    add w0, w1, w0
    str w0, [sp, #-16]!
    mov w0, #2
    lsl w0, w0, #2
    sxtw x0, w0
    add x1, x29, #-16
    ldr w0, [x1, x0]
    ldr w1, [sp], #16
    add w0, w1, w0
    str w0, [sp, #-16]!
    sub sp, sp, #16
    ldr w0, [x29, #-32]
    sxtw x0, w0
    str x0, [sp, #0]
    .section __TEXT,__cstring,cstring_literals
L.str3:
    .asciz "Array Sum: %d\n"
    .text
    adrp x0, L.str3@PAGE
    add x0, x0, L.str3@PAGEOFF
    bl _printf
    add sp, sp, #16
    mov w0, #50
    str w0, [sp, #-16]!
    mov w0, #4
    lsl w0, w0, #2
    sxtw x0, w0
    adrp x1, _g_arr@PAGE
    add x1, x1, _g_arr@PAGEOFF
    add x1, x1, x0
    ldr w0, [sp], #16
    str w0, [x1]
    sub sp, sp, #16
    mov w0, #4
    lsl w0, w0, #2
    sxtw x0, w0
    adrp x1, _g_arr@PAGE
    add x1, x1, _g_arr@PAGEOFF
    add x1, x1, x0
    ldr w0, [x1]
    sxtw x0, w0
    str x0, [sp, #0]
    .section __TEXT,__cstring,cstring_literals
L.str4:
    .asciz "Global Array[4]: %d\n"
    .text
    adrp x0, L.str4@PAGE
    add x0, x0, L.str4@PAGEOFF
    bl _printf
    add sp, sp, #16
    mov w0, #0
    str w0, [sp, #-16]!
.L5:
    ldr w0, [x29, #-48]
    str w0, [sp, #-16]!
    mov w0, #3
    ldr w1, [sp], #16
    cmp w1, w0
    cset w0, lt
    cmp w0, #0
    b.eq .L6
    sub sp, sp, #16
    ldr w0, [x29, #-48]
    sxtw x0, w0
    str x0, [sp, #0]
    .section __TEXT,__cstring,cstring_literals
L.str7:
    .asciz "Loop: %d\n"
    .text
    adrp x0, L.str7@PAGE
    add x0, x0, L.str7@PAGEOFF
    bl _printf
    add sp, sp, #16
    ldr w0, [x29, #-48]
    str w0, [sp, #-16]!
    mov w0, #1
    ldr w1, [sp], #16
    add w0, w1, w0
    str w0, [x29, #-48]
    b .L5
.L6:
    mov w0, #0
    str w0, [sp, #-16]!
.L8:
    ldr w0, [x29, #-64]
    str w0, [sp, #-16]!
    mov w0, #3
    ldr w1, [sp], #16
    cmp w1, w0
    cset w0, lt
    cmp w0, #0
    b.eq .L9
    ldr w0, [x29, #-64]
    str w0, [sp, #-16]!
    mov w0, #1
    ldr w1, [sp], #16
    cmp w1, w0
    cset w0, eq
    cmp w0, #0
    b.eq .L11
    b .L10
    b .L12
.L11:
.L12:
    sub sp, sp, #16
    ldr w0, [x29, #-64]
    sxtw x0, w0
    str x0, [sp, #0]
    .section __TEXT,__cstring,cstring_literals
L.str13:
    .asciz "For Loop: %d\n"
    .text
    adrp x0, L.str13@PAGE
    add x0, x0, L.str13@PAGEOFF
    bl _printf
    add sp, sp, #16
.L10:
    ldr w0, [x29, #-64]
    str w0, [sp, #-16]!
    mov w0, #1
    ldr w1, [sp], #16
    add w0, w1, w0
    str w0, [x29, #-64]
    b .L8
.L9:
    mov w0, #5
    str w0, [sp, #-16]!
    ldr w0, [sp], #16
    bl _factorial
    str w0, [sp, #-16]!
    sub sp, sp, #16
    ldr w0, [x29, #-80]
    sxtw x0, w0
    str x0, [sp, #0]
    .section __TEXT,__cstring,cstring_literals
L.str14:
    .asciz "Factorial(5): %d\n"
    .text
    adrp x0, L.str14@PAGE
    add x0, x0, L.str14@PAGEOFF
    bl _printf
    add sp, sp, #16
    sub sp, sp, #16
    mov w0, #9
    str w0, [sp, #0]
    mov w0, #10
    str w0, [sp, #8]
    mov w0, #1
    str w0, [sp, #-16]!
    mov w0, #2
    str w0, [sp, #-16]!
    mov w0, #3
    str w0, [sp, #-16]!
    mov w0, #4
    str w0, [sp, #-16]!
    mov w0, #5
    str w0, [sp, #-16]!
    mov w0, #6
    str w0, [sp, #-16]!
    mov w0, #7
    str w0, [sp, #-16]!
    mov w0, #8
    str w0, [sp, #-16]!
    ldr w7, [sp], #16
    ldr w6, [sp], #16
    ldr w5, [sp], #16
    ldr w4, [sp], #16
    ldr w3, [sp], #16
    ldr w2, [sp], #16
    ldr w1, [sp], #16
    ldr w0, [sp], #16
    bl _sum_many
    add sp, sp, #16
    str w0, [sp, #-16]!
    sub sp, sp, #16
    ldr w0, [x29, #-96]
    sxtw x0, w0
    str x0, [sp, #0]
    .section __TEXT,__cstring,cstring_literals
L.str15:
    .asciz "Sum Many: %d\n"
    .text
    adrp x0, L.str15@PAGE
    add x0, x0, L.str15@PAGEOFF
    bl _printf
    add sp, sp, #16
    mov w0, #65
    str w0, [sp, #-16]!
    sub sp, sp, #16
    ldr w0, [x29, #-112]
    sxtw x0, w0
    str x0, [sp, #0]
    .section __TEXT,__cstring,cstring_literals
L.str16:
    .asciz "Char: %c\n"
    .text
    adrp x0, L.str16@PAGE
    add x0, x0, L.str16@PAGEOFF
    bl _printf
    add sp, sp, #16
    mov w0, #0
    mov sp, x29
    ldp x29, x30, [sp], #16
    ret
