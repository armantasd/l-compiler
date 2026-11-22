section .text
global _start
_start: 
mov rbp, rsp
sub rsp, 3
mov BYTE[rbp - 0], 5
mov WORD[rbp - 2], 67
mov al, BYTE [rbp - 0]
mov bx, WORD [rbp - 2]
movsx bx, bl
add ax, bx
mov BYTE [rbp - 0], al
mov al, BYTE [rbp - 0]
mov bx, WORD [rbp - 2]
movsx bx, bl
add ax, bx
movzx rdi, al
mov rax, 60
syscall
