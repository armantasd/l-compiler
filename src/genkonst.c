#include"genkonst.h"

const char* Operaciju_matrica[][5] = {
	{"add al, bl\n", "sub al, bl\n", "imul bl\n", "cbw\nidiv bl\n", "cbw\nidiv bl\nmov al, ah\n"},
	{"add al, bl\n", "sub al, bl\n", "mul bl\n", "xor ah, ah\ndiv bl\n", "xor ah, ah\ndiv bl\nmov al, ah\n"},
	{"add ax, bx\n", "sub ax, bx\n", "imul bx\n", "cwd\nidiv bx\n", "cwd\nidiv bx\nmov ax, dx\n"},
	{"add ax, bx\n", "sub ax, bx\n", "mul bx\n", "xor dx, dx\ndiv bx\n", "xor dx, dx\ndiv bx\nmov ax, dx\n"},
	{"add eax, ebx\n", "sub eax, ebx\n", "imul ebx\n", "cdq\nidiv ebx\n", "cdq\nidiv ebx\nmov eax, edx\n"},
	{"add eax, ebx\n", "sub eax, ebx\n", "mul ebx\n", "xor edx, edx\ndiv ebx\n", "xor edx, edx\ndiv ebx\nmov eax, edx\n"},
	{"add rax, rbx\n", "sub rax, rbx\n", "imul rbx\n", "cqo\nidiv rbx\n", "cqo\nidiv rbx\nmov rax, rdx\n"},
	{"add rax, rbx\n", "sub rax, rbx\n", "mul rbx\n", "xor rdx, rdx\ndiv rbx\n", "xor rdx, rdx\ndiv rbx\nmov rax, rdx\n"},
	{"addss xmm0, xmm1\n", "subss xmm0, xmm1\n", "mulss xmm0, xmm1\n", "divss xmm0, xmm1\n", ""},
	{"addsd xmm0, xmm1\n", "subsd xmm0, xmm1\n", "mulsd xmm0, xmm1\n", "divsd xmm0, xmm1\n", ""},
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
