#include"parseris.h"
#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

static int indeksas = 0;

Pabaiga* Parsinti_pab(Tokenas* tokenai, int galas);
Kintamasis* Parsinti_kint_dek(Tokenas* tokenai, int galas, Kintamojo_tipas tipas);
Tokenas* Gauti_tok(Tokenas* tokenai, int dydis);
Tokenas* Pazvelgti_tok(Tokenas* tokenai, int dydis);
Kintamasis* Parsinti_kint_prisk(Tokenas* tokenai, int galas);
Kintamojo_tipas Parsinti_tipa(Tokenas* tokenai, int galas);
Kintamojo_tipas Parsinti_tipa_reisk(Tokenas* tokenai, int galas);

Reiskinys* Parsinti_reiskini(Tokenas* tokenai, int dydis, int praeitas_op)
{
	Reiskinys* reiskinys;
	Reiskinys* pirmas_reisk;
	Reiskinys* antras_reisk;
	Tokenas* pirmas_tok = Gauti_tok(tokenai, dydis);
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
			Kintamojo_tipas tipas = Parsinti_tipa_reisk(tokenai, dydis);
			if(tipas != -1){
				if(Gauti_tok(tokenai, dydis)->tipas != uzd_skliaustas){printf("Klaida: buvo tikimasi ')'\n"); exit(-1);};
				pirmas_reisk = malloc(sizeof(Reiskinys));
				Tokenas* tipo_keit = malloc(sizeof(Tokenas));
				tipo_keit->tipas = at_skliaustas;
				tipo_keit->reiksme = NULL;
				tipo_keit->reiksmes_dydis = tipas;
				pirmas_reisk->reiksme = tipo_keit;
				pirmas_reisk->antras_reisk = NULL;
				Reiskinys* reisk = Parsinti_reiskini(tokenai, dydis, AUKSTAS_PREC);
				pirmas_reisk->pirmas_reisk = reisk;
				break;
			}
			pirmas_reisk = Parsinti_reiskini(tokenai, dydis, -1);
			Tokenas* uzd_tok = Gauti_tok(tokenai, dydis);
			if(uzd_tok == NULL || uzd_tok->tipas != uzd_skliaustas){printf("Klaida: buvo tiketasi ')'\n"); exit(-1);};
			if(Pazvelgti_tok(tokenai, dydis)->tipas == semi){return pirmas_reisk;};
			break;
		case operatorius:
			if(pirmas_tok->reiksme == (char*)15 || pirmas_tok->reiksme == (char*)11){
				pirmas_reisk = malloc(sizeof(Reiskinys));
				pirmas_reisk->reiksme = pirmas_tok;
				pirmas_reisk->pirmas_reisk = Parsinti_reiskini(tokenai, dydis, AUKSCIAUS_PREC);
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
			Reiskinys* antras_reisk = Parsinti_reiskini(tokenai, dydis, AUKSTAS_PREC);
			pirmas_reisk->antras_reisk = antras_reisk;
			break;
		default:
			printf("Klaida: buvo tikimasi reiškinio\n");
			exit(-1);
	}
	while (true)
	{
		if((Pazvelgti_tok(tokenai, dydis) == NULL) || (Pazvelgti_tok(tokenai, dydis)->tipas == uzd_skliaustas) || (Pazvelgti_tok(tokenai, dydis)->tipas == semi)){return pirmas_reisk;}
		else if(Pazvelgti_tok(tokenai, dydis)->tipas != operatorius){printf("Klaida: buvo tikimasi operatoriaus, kito tokeno tipas yra %d\n", Pazvelgti_tok(tokenai, dydis)->tipas); exit(-1);}
		Tokenas* Operatorius = Pazvelgti_tok(tokenai, dydis);
		if(praeitas_op >= Operatorius->reiksmes_dydis)
		{
			return pirmas_reisk;
		}
		indeksas++;
		antras_reisk = Parsinti_reiskini(tokenai, dydis, Operatorius->reiksmes_dydis);
		reiskinys = malloc(sizeof(Reiskinys));
		reiskinys->reiksme = Operatorius;
		reiskinys->pirmas_reisk = pirmas_reisk;
		reiskinys->antras_reisk = antras_reisk;
		pirmas_reisk = reiskinys;
	}
}

Kintamojo_tipas Parsinti_tipa(Tokenas* tokenai, int galas){
	if(galas == 0){return -1;}
	switch(tokenai->tipas){
		case svsk: return Svsk;
		case ilgas_tok: return ilgas;
		case trsk_tok: return trsk;
		case dvigubas_tok: return dvigubas;
		case baitas_tok: return baitas;
		case zodis_tok: return zodis;
		case bezenklis_tok: {
			Kintamojo_tipas antrinis = Parsinti_tipa(tokenai + 1, galas - 1);
			if(antrinis == -1 || antrinis == trsk || antrinis == dvigubas){printf("Klaida: buvo tikimasi sveiko skaičiaus arba ilgo po raktažodžio \"beženklis\"\n"); exit(-1);}
			return antrinis + 1;
		}
		default: return -1;
	}
}

Kintamojo_tipas Parsinti_tipa_reisk(Tokenas* tokenai, int galas){
	if(galas == 0){return -1;}
	Tokenas* tokenas = Gauti_tok(tokenai, galas);
	switch(tokenas->tipas){
		case svsk: return Svsk;
		case ilgas_tok: return ilgas;
		case trsk_tok: return trsk;
		case dvigubas_tok: return dvigubas;
		case baitas_tok: return baitas;
		case zodis_tok: return zodis;
		case bezenklis_tok: {
			Kintamojo_tipas antrinis = Parsinti_tipa_reisk(tokenai + 1, galas - 1);
			if(antrinis == -1 || antrinis == trsk || antrinis == dvigubas){printf("Klaida: buvo tikimasi sveiko skaičiaus arba ilgo po raktažodžio \"beženklis\"\n"); exit(-1);}
			return antrinis + 1;
		}
		default: indeksas--; return -1;
	}
}

vektorius* Parsinti(vektorius* Tokenai)
{
	vektorius* teiginiai = Vektorius(sizeof(Teiginys));
	Tokenas* tokenai = Tokenai->reiksmes;
	for(int i = 0; i < Tokenai->elementu_sk; i++)
	{
		int j = 0;
		for(; j < Tokenai->elementu_sk - i; j++)
		{
			if(tokenai[i + j].tipas == semi)
			{
				break;
			}
		}
		Teiginys teiginys;
		switch(tokenai[i].tipas){
			case grizimas:
				teiginys.tipas = pabaiga;
				teiginys.reiksme = Parsinti_pab(tokenai + i, j);
				break;
			case identifikatorius:
				if(tokenai[i + 1].tipas == lygybe){
					teiginys.tipas = kintamojo_prisk;
					teiginys.reiksme = Parsinti_kint_prisk(tokenai + i, j);
				}
				break;
			default:
				Kintamojo_tipas tipas = Parsinti_tipa(tokenai + i, j);
				if(tipas != -1){
					teiginys.tipas = kintamojo_dek;
					teiginys.reiksme = Parsinti_kint_dek(tokenai + i, j - 1, tipas);
					break;
				}
				printf("Klaida: buvo tikimasi teiginio\n");
				exit(-1);
				break;
		}
		i += j;
		push_back(teiginiai, &teiginys);
	}
	return teiginiai;
}

Pabaiga* Parsinti_pab(Tokenas* tokenai, int galas)
{
	Pabaiga* pabaiga = malloc(sizeof(Pabaiga));
	indeksas = 0;
	pabaiga->reiskinys = Parsinti_reiskini(tokenai + 1, galas, -1);
	return pabaiga;
}

Kintamasis* Parsinti_kint_dek(Tokenas* tokenai, int galas, Kintamojo_tipas tipas){
	if(tokenai[0].tipas == bezenklis_tok){tokenai++;}
	if(tokenai[1].tipas != identifikatorius){
		printf("Klaida: buvo tikimasi identifikatoriaus\n");
		exit(-1);
	}
	Kintamasis* kintamasis = malloc(sizeof(Kintamasis));
	kintamasis->identas = tokenai + 1;
	kintamasis->tipas = tipas;
	if(tokenai[2].tipas == semi){
		kintamasis->reiksme = NULL;
	}
	else if(tokenai[2].tipas == lygybe)
	{
		indeksas = 0;
		kintamasis->reiksme = Parsinti_reiskini(tokenai + 3, galas, -1);
	}
	return kintamasis;
}

Kintamasis* Parsinti_kint_prisk(Tokenas* tokenai, int galas){
	Kintamasis* kintamasis = malloc(sizeof(Kintamasis));
	kintamasis->identas = tokenai;
	if(tokenai[2].tipas == semi){printf("Klaida: buvo tikimasi reiškino\n"); exit(-1);}
	indeksas = 0;
	kintamasis->reiksme = Parsinti_reiskini(tokenai + 2, galas, -1);
	return kintamasis;
}

Tokenas* Gauti_tok(Tokenas* tokenai, int dydis)
{
	if(indeksas >= dydis){
		return NULL;
	}
	indeksas++;
	return tokenai + indeksas - 1;
}
Tokenas* Pazvelgti_tok(Tokenas* tokenai, int dydis)
{
	if(indeksas >= dydis){
		return NULL;
	}
	return tokenai + indeksas;
}
