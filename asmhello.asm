section .text
bits 64
default rel
global saxpy_asm

saxpy_asm:
    mov r10, [rsp + 40]          
    xor eax, eax                 

loop_beta:
    cmp eax, ecx                 
    jge done                    

    movss xmm0, [r8 + rax*4]     
    mulss xmm0, xmm1             
    addss xmm0, [r9 + rax*4]     
    movss [r10 + rax*4], xmm0    

    inc eax                      
    jmp loop_beta

done:
    ret
    