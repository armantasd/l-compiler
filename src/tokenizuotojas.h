#include"vektoriai.h"
#ifndef TOKENIZUOTOJAS_H
#define TOKENIZUOTOJAS_H

typedef struct Tokenas Tokenas;

typedef enum {
	grizimas,
	semi,
	skaicius,
	at_skliaustas,
	uzd_skliaustas
} TokenuTipas;

struct Tokenas {
	TokenuTipas tipas;
	char* reiksme;
	int reiksmes_dydis;
};

extern vektorius* Tokenai;

void Tokenizuoti(char* tekstas, int dydis);

#endif
