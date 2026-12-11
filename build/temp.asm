section .text
global _start
_start: 
mov rbp, rsp
mov rax, 1
movzx rdi, al
mov rax, 60
syscall
