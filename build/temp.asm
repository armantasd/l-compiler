section .text
global _start
_start: 
mov rbp, rsp
sub rsp, 8
mov DWORD[rbp - 3], 5
mov eax, 1084227584
movd xmm0, eax
push rax
movq rax, xmm0
push rax
mov eax, DWORD [rbp - 3]
cvtsi2ss xmm0, eax
mov ebx, 1073741824
movd xmm1, ebx
subss xmm0, xmm1
mov rbx, rax
movq xmm1, xmm0
pop rax
movq xmm0, rax
pop rax
mulss xmm0, xmm1
movss DWORD [rbp - 7], xmm0
mov rax, 1
movzx rdi, al
mov rax, 60
syscall
