#include"vektoriai.h"
#include"tokenizuotojas.h"

#ifndef PARSERIS_H
#define PARSERIS_H

typedef struct Reiskinys Reiskinys;

typedef struct {
	Reiskinys* reiskinys;
} Pabaiga;

typedef enum {
	baitas,
	bbaitas,
	zodis,
	bzodis,
	Svsk,
	bsvsk,
	ilgas,
	bilgas,
	trsk,
	dvigubas
} Kintamojo_tipas;

struct Reiskinys {
	Tokenas* reiksme;
	Reiskinys* pirmas_reisk;
	Reiskinys* antras_reisk;
};

typedef struct {
	Tokenas* identas;
	Reiskinys* reiksme;
	Kintamojo_tipas tipas;
	int pos;
} Kintamasis;

typedef enum {
	pabaiga,
	kintamojo_dek,
	kintamojo_prisk
} Teiginio_tipas;

typedef struct {
	Teiginio_tipas tipas;
	void* reiksme;
} Teiginys;

vektorius* Parsinti(vektorius* Tokenai);

#endif
