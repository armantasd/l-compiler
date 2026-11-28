#include"vektoriai.h"
#ifndef TOKENIZUOTOJAS_H
#define TOKENIZUOTOJAS_H

#define PTR_I_RAIDE (char*)0xFF
#define ZEMAS_PREC 0
#define AUKSTAS_PREC 1
#define PLIUS NULL
#define MINUS (char*)1
#define KART (char*)2
#define DALYB (char*)3
#define MOD (char*)4

typedef struct Tokenas Tokenas;

typedef enum {
	grizimas,
	semi,
	skaicius,
	at_skliaustas,
	uzd_skliaustas,
	operatorius,
	svsk,
	ilgas_tok,
	identifikatorius,
	lygybe,
	bezenklis_tok,
	trsk_tok,
	dvigubas_tok,
	tr_skaicius,
	dvigubas_sk,
	baitas_tok,
	zodis_tok
} TokenuTipas;

struct Tokenas {
	TokenuTipas tipas;
	char* reiksme;
	int reiksmes_dydis;
};

typedef struct {
	char raide;
	Tokenas tokenas;
} Raidinis_tok;

typedef struct {
	char* raktazodis;
	Tokenas tokenas;
} Raktazodis;

extern vektorius* Tokenai;

void Tokenizuoti(char* tekstas, int dydis);

#endif
