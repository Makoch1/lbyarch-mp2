section .text
default rel
bits 64

global asmdistance
asmdistance:
    ; int asmdistance(int n, double *x1, double *x2, double *y1, double *y2, double *z)
    ; rcx = n
    ; rdx = x1
    ; r8  = x2
    ; r9  = y1
    ; rsp + 32 = y2
    ; rsp + 40 = z
    mov r10, [rsp + 40]
    mov r11, [rsp + 48]
    xor rbx, rbx

L1: 
    ; xmm0 = left side = (X2[i] - X1[i])^2
    movsd xmm0, [rdx + rbx]
    movsd xmm1, [r8 + rbx]
    subsd xmm0, xmm1
    mulsd xmm0, xmm0
    
    ; xmm2 = right side = (Y2[i] - Y1[i])^2
    movsd xmm2, [r9 + rbx]
    movsd xmm3, [r10 + rbx]
    subsd xmm2, xmm3
    mulsd xmm2, xmm2
    
    ; xmm0 = sqrt(left side + right side)
    addsd xmm0, xmm2
    sqrtsd xmm0, xmm0
    
    ; set z[i] to result
    movsd [r11 + rbx], xmm0
    
    add rbx, 8
    loop L1

    ret