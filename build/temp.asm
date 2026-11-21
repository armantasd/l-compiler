section .text
global _start
_start: 
mov rbp, rsp
sub rsp, 12
mov DWORD[rbp - 0], 1065353216
mov DWORD[rbp - 4], 1075838976
movss xmm0, DWORD[rbp - 0]
movss xmm1, DWORD[rbp - 4]
addss xmm0, xmm1
movss DWORD [rbp - 8], xmm0
mov rax, 1
movzx rdi, al
mov rax, 60
syscall
