section .text
global _start
_start: 
mov rbp, rsp
sub rsp, 9
mov DWORD[rbp - 3], 1086324736
mov DWORD[rbp - 7], 8
mov eax, DWORD [rbp - 7]
mov rbx, 7
movsx rax, eax
cmp rax, rbx
sete al
xor al, 1
mov BYTE [rbp - 8], al
mov al, BYTE [rbp - 8]
movzx rdi, al
mov rax, 60
syscall
