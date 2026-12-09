section .text
global _start
_start: 
mov rbp, rsp
sub rsp, 9
mov DWORD[rbp - 3], 1084227584
mov DWORD[rbp - 7], 1086324736
movss xmm0, DWORD[rbp - 3]
mov rbx, 5
cvtsi2ss xmm1, rbx
comiss xmm0, xmm1
sete al
push rax
movq rax, xmm0
push rax
movss xmm0, DWORD[rbp - 7]
mov rbx, 5
cvtsi2ss xmm1, rbx
comiss xmm0, xmm1
sete al
mov rbx, rax
movq xmm1, xmm0
pop rax
movq xmm0, rax
pop rax
or al, bl
xor al, 1
mov BYTE [rbp - 8], al
mov al, BYTE [rbp - 8]
movzx rdi, al
mov rax, 60
syscall
