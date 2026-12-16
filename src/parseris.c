#include"parseris.h"
#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

static int indeksas = 0;
static int galas;
static Tokenas* tokenai;

Pabaiga* Parsinti_pab();
Kintamasis* Parsinti_kint_dek(Kintamojo_tipas tipas);
Tokenas* Gauti_tok();
Tokenas* Pazvelgti_tok(int skaicius);
Kintamasis* Parsinti_kint_prisk();
Kintamojo_tipas Parsinti_tipa(int indeksas);
Kintamojo_tipas Parsinti_tipa_reisk();
Teiginys Parsinti_teigini(Tokenas* pirmas_tok);
kol_ciklas* Parsinti_kol();

Reiskinys* Parsinti_reiskini(int praeitas_op)
{
	Reiskinys* reiskinys;
	Reiskinys* pirmas_reisk;
	Reiskinys* antras_reisk;
	Tokenas* pirmas_tok = Gauti_tok();
	if(pirmas_tok == NULL){printf("Klaida: buvo tikimasi reiškinio\n"); exit(-1);};
	switch(pirmas_tok->tipas)
	{
		case skaicius:
		case tr_skaicius:
		case dvigubas_sk:
		case identifikatorius:
			pirmas_reisk = malloc(sizeof(Reiskinys));
			pirmas_reisk->reiksme = pirmas_tok;
			break;
		case at_skliaustas:
			Kintamojo_tipas tipas = Parsinti_tipa_reisk();
			if(tipas != -1){
				if(Gauti_tok()->tipas != uzd_skliaustas){printf("Klaida: buvo tikimasi ')'\n"); exit(-1);};
				pirmas_reisk = malloc(sizeof(Reiskinys));
				Tokenas* tipo_keit = malloc(sizeof(Tokenas));
				tipo_keit->tipas = at_skliaustas;
				tipo_keit->reiksme = NULL;
				tipo_keit->reiksmes_dydis = tipas;
				pirmas_reisk->reiksme = tipo_keit;
				pirmas_reisk->antras_reisk = NULL;
				Reiskinys* reisk = Parsinti_reiskini(AUKSTAS_PREC);
				pirmas_reisk->pirmas_reisk = reisk;
				break;
			}
			pirmas_reisk = Parsinti_reiskini(-1);
			Tokenas* uzd_tok = Gauti_tok();
			if(uzd_tok == NULL || uzd_tok->tipas != uzd_skliaustas){printf("Klaida: buvo tiketasi ')'\n"); exit(-1);};
			if((Pazvelgti_tok(1)->tipas == semi) || (Pazvelgti_tok(1)->tipas == at_ving_skliaust)){return pirmas_reisk;};
			break;
		case operatorius:
			if(pirmas_tok->reiksme == (char*)15 || pirmas_tok->reiksme == (char*)11){
				pirmas_reisk = malloc(sizeof(Reiskinys));
				pirmas_reisk->reiksme = pirmas_tok;
				pirmas_reisk->pirmas_reisk = Parsinti_reiskini(AUKSCIAUS_PREC);
				pirmas_reisk->antras_reisk = NULL;
				break;
			}
			else if(pirmas_tok->reiksme != (char*)1){printf("Klaida: buvo tikimasi reiškinio\n");exit(-1);}
			pirmas_reisk = malloc(sizeof(Reiskinys));
			Tokenas* neigimas = malloc(sizeof(Tokenas));
			Tokenas* minus_vienas = malloc(sizeof(Tokenas));
			neigimas->tipas = operatorius;
			neigimas->reiksme = KART;
			neigimas->reiksmes_dydis = AUKSTAS_PREC;
			minus_vienas->tipas = skaicius;
			minus_vienas->reiksme = (char*)-1;
			minus_vienas->reiksmes_dydis = -1;
			pirmas_reisk->reiksme = neigimas;
			Reiskinys* pirmesnis_reiskinys = malloc(sizeof(Reiskinys));
			pirmas_reisk->pirmas_reisk = pirmesnis_reiskinys;
			pirmas_reisk->pirmas_reisk->reiksme = minus_vienas;
			Reiskinys* antras_reisk = Parsinti_reiskini(AUKSTAS_PREC);
			pirmas_reisk->antras_reisk = antras_reisk;
			break;
		default:
			printf("Klaida: buvo tikimasi reiškinio\n");
			exit(-1);
	}
	while (true)
	{
		if((Pazvelgti_tok(1) == NULL) || (Pazvelgti_tok(1)->tipas == uzd_skliaustas) || (Pazvelgti_tok(1)->tipas == semi) || (Pazvelgti_tok(1)->tipas == at_ving_skliaust)){return pirmas_reisk;}
		else if(Pazvelgti_tok(1)->tipas != operatorius){printf("Klaida: buvo tikimasi operatoriaus, kito tokeno tipas yra %d\n", Pazvelgti_tok(1)->tipas); exit(-1);}
		Tokenas* Operatorius = Pazvelgti_tok(1);
		if(praeitas_op >= Operatorius->reiksmes_dydis)
		{
			return pirmas_reisk;
		}
		indeksas++;
		antras_reisk = Parsinti_reiskini(Operatorius->reiksmes_dydis);
		reiskinys = malloc(sizeof(Reiskinys));
		reiskinys->reiksme = Operatorius;
		reiskinys->pirmas_reisk = pirmas_reisk;
		reiskinys->antras_reisk = antras_reisk;
		pirmas_reisk = reiskinys;
	}
}

Kintamojo_tipas Parsinti_tipa(int indeksas){
	if(Pazvelgti_tok(indeksas) == NULL){return -1;}
	switch(Pazvelgti_tok(indeksas)->tipas){
		case svsk: return Svsk;
		case ilgas_tok: return ilgas;
		case trsk_tok: return trsk;
		case dvigubas_tok: return dvigubas;
		case baitas_tok: return baitas;
		case zodis_tok: return zodis;
		case bezenklis_tok: {
			Kintamojo_tipas antrinis = Parsinti_tipa(indeksas + 1);
			if(antrinis == -1 || antrinis == trsk || antrinis == dvigubas){printf("Klaida: buvo tikimasi sveiko skaičiaus arba ilgo po raktažodžio \"beženklis\"\n"); exit(-1);}
			return antrinis + 1;
		}
		default: return -1;
	}
}

Kintamojo_tipas Parsinti_tipa_reisk(){
	if(Pazvelgti_tok(1) == NULL){return -1;}
	Tokenas* tokenas = Gauti_tok();
	switch(tokenas->tipas){
		case svsk: return Svsk;
		case ilgas_tok: return ilgas;
		case trsk_tok: return trsk;
		case dvigubas_tok: return dvigubas;
		case baitas_tok: return baitas;
		case zodis_tok: return zodis;
		case bezenklis_tok: {
			Kintamojo_tipas antrinis = Parsinti_tipa_reisk();
			if(antrinis == -1 || antrinis == trsk || antrinis == dvigubas){printf("Klaida: buvo tikimasi sveiko skaičiaus arba ilgo po raktažodžio \"beženklis\"\n"); exit(-1);}
			return antrinis + 1;
		}
		default: indeksas--; return -1;
	}
}

vektorius* Parsinti(vektorius* Tokenai){
	vektorius* teiginiai = Vektorius(sizeof(Teiginys));
	tokenai = Tokenai->reiksmes;
	galas = Tokenai->elementu_sk;
	while(indeksas < galas){
		Tokenas* pirmas = Pazvelgti_tok(1);
		if(pirmas == NULL || pirmas->tipas == semi && Pazvelgti_tok(2) == NULL){return teiginiai;}
		Teiginys teiginys = Parsinti_teigini(pirmas);
		push_back(teiginiai, &teiginys);
	}
	return teiginiai;
}

Teiginys Parsinti_teigini(Tokenas* pirmas_tok){
	Teiginys teiginys;
	switch(pirmas_tok->tipas){
		case grizimas:
			teiginys.tipas = pabaiga;
			Gauti_tok();
			teiginys.reiksme = Parsinti_pab();
			break;
		case identifikatorius:
			teiginys.tipas = kintamojo_prisk;
			teiginys.reiksme = Parsinti_kint_prisk();
			indeksas++;
			break;
		case at_ving_skliaust:
			Gauti_tok();
			teiginys.tipas = at_skopas;
			teiginys.reiksme = NULL;
			break;
		case uzd_ving_skliaust:
			Gauti_tok();
			teiginys.tipas = uzd_skopas;
			teiginys.reiksme = NULL;
			break;
		case jei_tok:
			Gauti_tok();
			teiginys.tipas = jei_teig;
			teiginys.reiksme = Parsinti_reiskini(-1);
			break;
		case kitaip_jei_tok:
			Gauti_tok();
			teiginys.tipas = kitaip_jei_teig;
			teiginys.reiksme = Parsinti_reiskini(-1);
			break;
		case kitaip_tok:
			Gauti_tok();
			teiginys.tipas = kitaip_teig;
			teiginys.reiksme = NULL;
			break;
		case kol_dar_tok:
			Gauti_tok();
			teiginys.tipas = kol_dar_teig;
			teiginys.reiksme = Parsinti_reiskini(-1);
			break;
		case daryk_tok:
			Gauti_tok();
			teiginys.tipas = daryk_teig;
			teiginys.reiksme = NULL;
			break;
		case kol_tok:
			Gauti_tok();
			teiginys.tipas = kol_teig;
			teiginys.reiksme = Parsinti_kol();
			break;
		case kitas_tok:
			Gauti_tok();
			teiginys.tipas = kitas_teig;
			teiginys.reiksme = NULL;
			break;
		case istrukti_tok:
			Gauti_tok();
			teiginys.tipas = istrukti_teig;
			teiginys.reiksme = NULL;
			break;
		case semi:
			Gauti_tok();
			return Parsinti_teigini(Pazvelgti_tok(1));
		default:
			Kintamojo_tipas tipas = Parsinti_tipa(1);
			if(tipas != -1){
				teiginys.tipas = kintamojo_dek;
				teiginys.reiksme = Parsinti_kint_dek(tipas);
				indeksas++;
				break;
			}
			printf("Klaida: buvo tikimasi teiginio, tipas yra: %d\n", pirmas_tok->tipas);
			exit(-1);
			break;
	}
	return teiginys;
}

kol_ciklas* Parsinti_kol(){
	kol_ciklas* ciklo_strukt = malloc(sizeof(kol_ciklas));
	Tokenas* pirmas_tok = Pazvelgti_tok(1);
	if(pirmas_tok == NULL){printf("Klaida: buvo tikimasi teiginio po 'kol'\n"); exit(-1);}
	if(pirmas_tok->tipas != semi){
		ciklo_strukt->pirmas_teig = malloc(sizeof(Teiginys));
		*(ciklo_strukt->pirmas_teig) = Parsinti_teigini(pirmas_tok);
	} else {ciklo_strukt->pirmas_teig = NULL; Gauti_tok();}
	ciklo_strukt->salyga = Parsinti_reiskini(-1);
	if(Gauti_tok()->tipas != semi){printf("Klaida: buvo tikimasi kabliataškio skiriančio sąlygą nuo teiginio\n"); exit(-1);}
	Tokenas* antras_tok = Pazvelgti_tok(1);
	if(antras_tok == NULL){printf("Klaida: buvo tikimasi antro teiginio po salygos 'kol' konstrukcijoje\n"); exit(-1);}
	if(antras_tok->tipas != semi){
		ciklo_strukt->antras_teig = malloc(sizeof(Teiginys));
		*(ciklo_strukt->antras_teig) = Parsinti_teigini(antras_tok);
	} else {ciklo_strukt->antras_teig = NULL; Gauti_tok();}
	return ciklo_strukt;
}

Pabaiga* Parsinti_pab(){
	Pabaiga* pabaiga = malloc(sizeof(Pabaiga));
	pabaiga->reiskinys = Parsinti_reiskini(-1);
	return pabaiga;
}

Kintamasis* Parsinti_kint_dek(Kintamojo_tipas tipas){
	if(Pazvelgti_tok(1)->tipas == bezenklis_tok){indeksas++;}
	indeksas++;
	Tokenas* identas = Gauti_tok();
	if(identas->tipas != identifikatorius){printf("Klaida: buvo tikimasi identifikatoriaus\n"); exit(-1);}
	Kintamasis* kintamasis = malloc(sizeof(Kintamasis));
	kintamasis->identas = identas;
	kintamasis->tipas = tipas;
	if(Pazvelgti_tok(1) == NULL){printf("Klaida: buvo tikimasi ';'\n"); exit(-1);}
	if(Pazvelgti_tok(1)->tipas == semi){kintamasis->reiksme = NULL;}
	else{
		if(Gauti_tok()->tipas != lygybe){printf("Klaida: buvo tikimasi lygybės\n"); exit(-1);}
		kintamasis->reiksme = Parsinti_reiskini(-1);
	}
	return kintamasis;
}

Kintamasis* Parsinti_kint_prisk(){
	Kintamasis* kintamasis = malloc(sizeof(Kintamasis));
	kintamasis->identas = Gauti_tok();
	if(Pazvelgti_tok(1) == NULL){printf("Klaida: buvo tikimasi lygybės arba kabliataškio\n"); exit(-1);}
	Tokenas* Lygybe = Gauti_tok();
	if(Lygybe->tipas == lygybe){
		kintamasis->reiksme = Parsinti_reiskini(-1);
	}
	else if(Lygybe->tipas == operatorius){
		Tokenas* Kitas_tok = Gauti_tok();
		if(Kitas_tok->tipas == NULL || Kitas_tok->tipas != lygybe){printf("Klaida: buvo tikimasi lygybės po operatoriaus"); exit(-1);}
		Reiskinys* reiskinys = malloc(sizeof(Reiskinys));
		reiskinys->reiksme = Lygybe;
		Reiskinys* pirmas_reisk = malloc(sizeof(Reiskinys));
		pirmas_reisk->reiksme = kintamasis->identas;
		reiskinys->pirmas_reisk = pirmas_reisk;
		reiskinys->antras_reisk = Parsinti_reiskini(-1);
		kintamasis->reiksme = reiskinys;
	}
	else {
		printf("Klaida: tikėtasi operatoriaus arba lygybės\n");
		exit(-1);
	}
	return kintamasis;
}

Tokenas* Gauti_tok()
{
	if(indeksas >= galas){
		return NULL;
	}
	indeksas++;
	return tokenai + indeksas - 1;
}
Tokenas* Pazvelgti_tok(int skaicius)
{
	if(indeksas + skaicius > galas){
		return NULL;
	}
	return tokenai + indeksas + skaicius - 1;
}
