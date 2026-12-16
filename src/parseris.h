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
	kintamojo_prisk,
	at_skopas,
	uzd_skopas,
	jei_teig,
	kitaip_jei_teig,
	kitaip_teig,
	daryk_teig,
	kol_dar_teig,
	kol_teig,
	kitas_teig,
	istrukti_teig
} Teiginio_tipas;

typedef struct {
	Teiginio_tipas tipas;
	void* reiksme;
} Teiginys;

typedef struct {
	Teiginys* pirmas_teig;
	Reiskinys* salyga;
	Teiginys* antras_teig;
} kol_ciklas;

vektorius* Parsinti(vektorius* Tokenai);

#endif
