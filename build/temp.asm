section .text
global _start
_start: 
mov rbp, rsp
sub rsp, 12
mov DWORD[rbp - 3], 10
mov DWORD[rbp - 7], 1
mov DWORD[rbp - 11], 1
mov eax, DWORD [rbp - 7]
mov DWORD [rbp - 15], eax
sub rsp, 4
.kol0: 
mov eax, DWORD [rbp - 3]
mov rbx, 2
movsx rax, eax
cmp rax, rbx
setg al
cmp al, 0
je .kol1
mov eax, DWORD [rbp - 7]
mov ebx, DWORD [rbp - 11]
add eax, ebx
mov DWORD [rbp - 7], eax
mov eax, DWORD [rbp - 15]
mov DWORD [rbp - 11], eax
mov eax, DWORD [rbp - 7]
mov DWORD [rbp - 15], eax
mov eax, DWORD [rbp - 3]
mov rbx, 1
movsx rax, eax
sub rax, rbx
mov DWORD [rbp - 3], eax
jmp .kol0
.kol1: 
add rsp, 4
mov eax, DWORD [rbp - 7]
movzx rdi, al
mov rax, 60
syscall
