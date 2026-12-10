section .text
global _start
_start: 
mov rbp, rsp
sub rsp, 4
mov DWORD[rbp - 3], 1
