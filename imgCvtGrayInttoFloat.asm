section .data
    divisor dd 255.0

section .text
    bits 64
    default rel
    global imgCvtGrayInttoFloat

imgCvtGrayInttoFloat:
    push rbp
    mov rbp, rsp
    push rsi
    push rdi

    mov rax, rcx
    imul rax, rdx
    mov r10, rax

    mov rsi, r8
    mov rdi, r9
    xor r11, r11

    movss xmm1, [divisor]

convertLoop:
    cmp r11, r10
    jge doneLoop

    movzx eax, byte [rsi + r11]
    cvtsi2ss xmm0, eax
    divss xmm0, xmm1
    movss [rdi + r11*4], xmm0

    inc r11
    jmp convertLoop

doneLoop:
    pop rdi
    pop rsi
    pop rbp
    ret