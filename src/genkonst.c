#include"genkonst.h"

const char* Operaciju_matrica[][16] = {
	{"add al, bl\n", "sub al, bl\n", "imul bl\n", "cbw\nidiv bl\n", "cbw\nidiv bl\nmov al, ah\n", "cmp al, bl\nsete al\n", "cmp al, bl\nsetl al\n", "cmp al, bl\nsetg al\n", "cmp al, bl\nsetle al\n", "cmp al, bl\nsetge al\n", "cmp al, bl\nsetne al\n", "xor al, 1\n", "or al, bl\n", "and al, bl\n", "xor al, bl\n", "not al\n"},
	{"add al, bl\n", "sub al, bl\n", "mul bl\n", "xor ah, ah\ndiv bl\n", "xor ah, ah\ndiv bl\nmov al, ah\n", "cmp al, bl\nsete al\n", "cmp al, bl\nsetb al\n", "cmp al, bl\nseta al\n", "cmp al, bl\nsetbe al\n", "cmp al, bl\nsetae al\n", "cmp al, bl\nsetne al\n", "xor al, 1\n", "or al, bl\n", "and al, bl\n", "xor al, bl\n", "not al\n"},
	{"add ax, bx\n", "sub ax, bx\n", "imul bx\n", "cwd\nidiv bx\n", "cwd\nidiv bx\nmov ax, dx\n", "cmp ax, bx\nsete al\n", "cmp ax, bx\nsetl al\n", "cmp ax, bx\nsetg al\n", "cmp ax, bx\nsetle al\n", "cmp ax, bx\nsetge al\n", "cmp ax, bx\nsetne al\n", "xor ax, 1\n", "or ax, bx\n", "and ax, bx\n", "xor ax, bx\n", "nor ax, 0\n"},
	{"add ax, bx\n", "sub ax, bx\n", "mul bx\n", "xor dx, dx\ndiv bx\n", "xor dx, dx\ndiv bx\nmov ax, dx\n", "cmp ax, bx\nsete al\n", "cmp ax, bx\nsetb al\n", "cmp ax, bx\nseta al\n", "cmp ax, bx\nsetbe al\n", "cmp ax, bx\nsetae al\n", "cmp ax, bx\nsetne al\n", "xor ax, 1\n", "or ax, bx\n", "and ax, bx\n", "xor ax, bx\n", "not ax\n"},
	{"add eax, ebx\n", "sub eax, ebx\n", "imul ebx\n", "cdq\nidiv ebx\n", "cdq\nidiv ebx\nmov eax, edx\n", "cmp eax, ebx\nsete al\n", "cmp eax, ebx\nsetl al\n", "cmp eax, ebx\nsetg al\n", "cmp eax, ebx\nsetle al\n", "cmp eax, ebx\nsetge al\n", "cmp eax, ebx\nsetne al\n", "xor eax, 1\n", "or eax, ebx\n", "and eax, ebx\n", "xor eax, ebx\n", "not eax\n"},
	{"add eax, ebx\n", "sub eax, ebx\n", "mul ebx\n", "xor edx, edx\ndiv ebx\n", "xor edx, edx\ndiv ebx\nmov eax, edx\n", "cmp eax, ebx\nsete al\n", "cmp eax, ebx\nsetb al\n", "cmp eax, ebx\nseta al\n", "cmp eax, ebx\nsetbe al\n", "cmp eax, ebx\nsetae al\n", "cmp eax, ebx\nsetne al\n", "xor eax, 1\n", "or eax, ebx\n", "and eax, ebx\n", "xor eax, ebx\n", "not eax\n"},
	{"add rax, rbx\n", "sub rax, rbx\n", "imul rbx\n", "cqo\nidiv rbx\n", "cqo\nidiv rbx\nmov rax, rdx\n", "cmp rax, rbx\nsete al\n", "cmp rax, rbx\nsetl al\n", "cmp rax, rbx\nsetg al\n", "cmp rax, rbx\nsetle al\n", "cmp rax, rbx\nsetge al\n", "cmp rax, rbx\nsetne al\n", "xor rax, 1\n", "or rax, rbx\n", "and rax, rbx\n", "xor rax, rbx\n", "not rax\n"},
	{"add rax, rbx\n", "sub rax, rbx\n", "mul rbx\n", "xor rdx, rdx\ndiv rbx\n", "xor rdx, rdx\ndiv rbx\nmov rax, rdx\n", "cmp rax, rbx\nsete al\n", "cmp rax, rbx\nsetb al\n", "cmp rax, rbx\nseta al\n", "cmp rax, rbx\nsetbe al\n", "cmp rax, rbx\nsetae al\n", "cmp rax, rbx\nsetne al\n", "xor rax, 1\n", "or rax, rbx\n", "and rax, rbx\n", "xor rax, rbx\n", "not rax\n"},
	{"addss xmm0, xmm1\n", "subss xmm0, xmm1\n", "mulss xmm0, xmm1\n", "divss xmm0, xmm1\n", "", "comiss xmm0, xmm1\nsete al\n", "comiss xmm0, xmm1\nsetl al\n", "comiss xmm0, xmm1\nsetg al\n", "comiss xmm0, xmm1\nsetle al\n", "comiss xmm0, xmm1\nsetge al\n", "comiss xmm0, xmm1\nsetne al\n", "", "orps xmm0, xmm1\n", "andps xmm0, xmm1\n", "xorps xmm0, xmm1\n", "pcmpeqs xmm1, xmm1\nxorps xmm0, xmm1\n"},
	{"addsd xmm0, xmm1\n", "subsd xmm0, xmm1\n", "mulsd xmm0, xmm1\n", "divsd xmm0, xmm1\n", "", "comisd xmm0, xmm1\nsete al\n", "comisd xmm0, xmm1\nsetl al\n", "comisd xmm0, xmm1\nsetg al\n", "comisd xmm0, xmm1\nsetle al\n", "comisd xmm0, xmm1\nsetge al\n", "comiss xmm0. xmm1\nsetne al\n", "", "orpd xmm0, xmm1\n", "andpd xmm0, xmm1\n", "xorpd xmm0, xmm1\n", "pcmpeqd xmm1, xmm1\nxorpd xmm0, xmm1\n"},
};

const char* vertimu_matrica_a[][10] = {
	{"", "", "movsx ax, al\n", "movsx ax, al\n", "movsx eax, al\n", "movsx eax, al\n", "movsx rax, al\n", "movsx rax, al\n", "movsx eax, al\n cvtsi2ss xmm0, eax\n", "movsx rax, al\n cvtsi2sd xmm0, rax\n"},
	{"", "", "movzx ax, al\n", "movzx ax, al\n", "movzx eax, al\n", "movzx eax, al\n", "movzx rax, al\n", "movzx rax, al\n", "movzx eax, al\n cvtsi2ss xmm0, eax\n", "movzx rax, al\n cvtsi2sd xmm0, rax\n"},
	{"", "", "", "", "movsx eax, ax\n", "movsx eax, ax\n", "movsx rax, ax\n", "movsx rax, ax\n", "movsx eax, ax\n cvtsi2ss xmm0, eax\n", "movsx rax, ax\n cvtsi2sd xmm0, rax\n"},
	{"", "", "", "", "movzx eax, ax\n", "movzx eax, ax\n", "movzx rax, ax\n", "movzx rax, ax\n", "movzx eax, ax\n cvtsi2ss xmm0, eax\n", "movzx rax, ax\n cvtsi2sd xmm0, rax\n"},
	{"", "", "", "", "", "", "movsx rax, eax\n", "movsx rax, eax\n", "cvtsi2ss xmm0, eax\n", "cvtsi2sd xmm0, eax\n"},
	{"", "", "", "", "", "", "movzx rax, eax\n", "movzx rax, eax\n", "cvtsi2ss xmm0, eax\n", "cvtsi2sd xmm0, eax\n"},
	{"", "", "", "", "", "", "", "", "cvtsi2ss xmm0, rax\n", "cvtsi2sd xmm0, rax\n"},
	{"", "", "", "", "", "", "", "", "cvtsi2ss xmm0, rax\n", "cvtsi2sd xmm0, rax\n"},
	{"cvttss2si eax, xmm0\n", "cvttss2si eax, xmm0\n", "cvttss2si eax, xmm0\n", "cvttss2si eax, xmm0\n", "cvttss2si eax, xmm0\n", "cvttss2si eax, xmm0\n", "cvttss2si rax, xmm0\n", "cvttss2si rax, xmm0\n", "", "cvtss2sd xmm0, xmm0\n"},
	{"cvttsd2si eax, xmm0\n", "cvttsd2si eax, xmm0\n", "cvttsd2si eax, xmm0\n", "cvttsd2si eax, xmm0\n", "cvttsd2si eax, xmm0\n", "cvttsd2si eax, xmm0\n", "cvttsd2si rax, xmm0\n", "cvttsd2si rax, xmm0\n", "cvtsd2ss xmm0, xmm0\n", ""}
};

const char* vertimu_matrica_b[][10] = {
	{"", "", "movsx bx, bl\n", "movsx bx, bl\n", "movsx ebx, bl\n", "movsx ebx, bl\n", "movsx rbx, bl\n", "movsx rbx, bl\n", "movsx ebx, bl\n cvtsi2ss xmm1, ebx\n", "movsx rbx, bl\n cvtsi2sd xmm1, rbx\n"},
	{"", "", "movzx bx, bl\n", "movzx bx, bl\n", "movzx ebx, bl\n", "movzx ebx, bl\n", "movzx rbx, bl\n", "movzx rbx, bl\n", "movzx ebx, bl\n cvtsi2ss xmm1, ebx\n", "movzx rbx, bl\n cvtsi2sd xmm1, rbx\n"},
	{"", "", "", "", "movsx ebx, bx\n", "movsx ebx, bx\n", "movsx rbx, bx\n", "movsx rbx, bx\n", "movsx ebx, bx\n cvtsi2ss xmm1, ebx\n", "movsx rbx, bx\n cvtsi2sd xmm1, rbx\n"},
	{"", "", "", "", "movzx ebx, bx\n", "movzx ebx, bx\n", "movzx rbx, bx\n", "movzx rbx, bx\n", "movzx ebx, bx\n cvtsi2ss xmm1, ebx\n", "movzx rbx, bx\n cvtsi2sd xmm1, rbx\n"},
	{"", "", "", "", "", "", "movsx rbx, ebx\n", "movsx rbx, ebx\n", "cvtsi2ss xmm1, ebx\n", "cvtsi2sd xmm1, ebx\n"},
	{"", "", "", "", "", "", "movzx rbx, ebx\n", "movzx rbx, ebx\n", "cvtsi2ss xmm1, ebx\n", "cvtsi2sd xmm1, ebx\n"},
	{"", "", "", "", "", "", "", "", "cvtsi2ss xmm1, rbx\n", "cvtsi2sd xmm1, rbx\n"},
	{"", "", "", "", "", "", "", "", "cvtsi2ss xmm1, rbx\n", "cvtsi2sd xmm1, rbx\n"},
	{"cvttss2si ebx, xmm1\n", "cvttss2si ebx, xmm1\n", "cvttss2si ebx, xmm1\n", "cvttss2si ebx, xmm1\n", "cvttss2si ebx, xmm1\n", "cvttss2si ebx, xmm1\n", "cvttss2si rbx, xmm1\n", "cvttss2si rbx, xmm1\n", "", "cvtss2sd xmm1, xmm1\n"},
	{"cvttsd2si ebx, xmm1\n", "cvttsd2si ebx, xmm1\n", "cvttsd2si ebx, xmm1\n", "cvttsd2si ebx, xmm1\n", "cvttsd2si ebx, xmm1\n", "cvttsd2si ebx, xmm1\n", "cvttsd2si rbx, xmm1\n", "cvttsd2si rbx, xmm1\n", "cvtsd2ss xmm1, xmm1\n", ""}
};
