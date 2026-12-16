#include"vektoriai.h"
#ifndef TOKENIZUOTOJAS_H
#define TOKENIZUOTOJAS_H

#define PTR_I_RAIDE (char*)0xFF

#define ZEMAS_PREC 0
#define AUKSTAS_PREC 1
#define AUKSTESN_PREC 2
#define AUKSCIAUS_PREC 3

#define PLIUS NULL
#define MINUS (char*)1
#define KART (char*)2
#define DALYB (char*)3
#define MOD (char*)4
#define LYGU (char*)5
#define MAZIAU (char*) 6
#define DAUGIAU (char*) 7
#define MAZIAU_ARBA_LYGU (char*) 8
#define DAUGIAU_ARBA_LYGU (char*) 9
#define NELYGU (char*) 10
#define NE (char*) 11
#define ARBA (char*) 12
#define IR (char*) 13
#define XOR (char*) 14
#define NEGACIJA (char*)15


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
	zodis_tok,
	at_ving_skliaust,
	uzd_ving_skliaust,
	jei_tok,
	kitaip_jei_tok,
	kitaip_tok,
	kol_dar_tok,
	daryk_tok,
	kol_tok,
	kitas_tok,
	istrukti_tok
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
