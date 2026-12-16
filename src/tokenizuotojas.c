#include"tokenizuotojas.h"
#include"vektoriai.h"
#include<stddef.h>
#include<string.h>
#include<ctype.h>
#include<stdbool.h>
#include<stdio.h>
#include<stdlib.h>

const Raidinis_tok Raidiniai_tokenai[] = {
	{';', {semi, NULL, 0}},
	{'(', {at_skliaustas, PTR_I_RAIDE, AUKSCIAUS_PREC}},
	{')', {uzd_skliaustas, PTR_I_RAIDE, AUKSCIAUS_PREC}},
	{'+', {operatorius, PLIUS, AUKSTESN_PREC}},
	{'-', {operatorius, MINUS, AUKSTESN_PREC}},
	{'*', {operatorius, KART, AUKSCIAUS_PREC}},
	{'/', {operatorius, DALYB, AUKSCIAUS_PREC}},
	{'%', {operatorius, MOD, AUKSCIAUS_PREC}},
	{'=', {lygybe, NULL, 0}},
	{'>', {operatorius, DAUGIAU, AUKSTAS_PREC}},
	{'<', {operatorius, MAZIAU, AUKSTAS_PREC}},
	{'|', {operatorius, ARBA, ZEMAS_PREC}},
	{'&', {operatorius, IR, ZEMAS_PREC}},
	{'$', {operatorius, XOR, ZEMAS_PREC}},
	{'!', {operatorius, NE, ZEMAS_PREC}},
	{'~', {operatorius, NEGACIJA, ZEMAS_PREC}},
	{'{', {at_ving_skliaust, NULL, 0}},
	{'}', {uzd_ving_skliaust, NULL, 0}}
};

const Raktazodis palyginimai[] = {
	{"==", {operatorius, LYGU, AUKSTAS_PREC}},
	{">=", {operatorius, DAUGIAU_ARBA_LYGU, AUKSTAS_PREC}},
	{"<=", {operatorius, MAZIAU_ARBA_LYGU, AUKSTAS_PREC}},
	{"!=", {operatorius, NELYGU, AUKSTAS_PREC}}
};

const Raktazodis raktazodziai[] = {
	{"svsk", {svsk, NULL, 4}},
	{"pabaiga", {grizimas, NULL, 7}},
	{"ilgas", {ilgas_tok, NULL, 5}},
	{"bezenklis", {bezenklis_tok, NULL, 9}},
	{"trsk", {trsk_tok, NULL, 4}},
	{"dvigubas", {dvigubas_tok, NULL, 8}},
	{"baitas", {baitas_tok, NULL, 6}},
	{"zodis", {zodis_tok, NULL, 5}},
	{"raide", {baitas_tok, NULL, 5}},
	{"boolas", {baitas_tok, NULL, 6}},
	{"jei", {jei_tok, NULL, 3}},
	{"kitaip jei", {kitaip_jei_tok, NULL, 10}},
	{"kitaip", {kitaip_tok, NULL, 6}},
	{"kol dar", {kol_dar_tok, NULL, 7}},
	{"daryk", {daryk_tok, NULL, 5}},
	{"kol", {kol_tok, NULL, 3}},
	{"kitas", {kitas_tok, NULL, 5}},
	{"istrukti", {istrukti_tok, NULL, 8}}
};

vektorius* Tokenai;

bool Tokenizuoti_raide(char* Raide) {
	for(long unsigned int i = 0; i < sizeof(Raidiniai_tokenai) / sizeof(Raidinis_tok); i++){
		if(*Raide == Raidiniai_tokenai[i].raide){
			Tokenas tokenas = Raidiniai_tokenai[i].tokenas;
			if(tokenas.reiksme == PTR_I_RAIDE){tokenas.reiksme = Raide;}
			push_back(Tokenai, &tokenas);
			return true;
		}
	}
	return false;
}

bool Tokenizuoti_palyg(char* zodis, int galas, int* indeksas) {
	for(long unsigned int i = 0; i < sizeof(palyginimai) / sizeof(Raktazodis); i++)
	{
		Raktazodis raktas = palyginimai[i];
		if(2 > galas){continue;}
		if(strncmp(zodis, raktas.raktazodis, 2) == 0){
			Tokenas tokenas = raktas.tokenas;
			push_back(Tokenai, &tokenas);
			*indeksas += 1;
			return true;
		}
	}
	return false;
}

bool Tokenizuoti_rakt(char* zodis, int galas, int* indeksas) {
	for(long unsigned int i = 0; i < sizeof(raktazodziai) / sizeof(Raktazodis); i++)
	{
		Raktazodis raktas = raktazodziai[i];
		if(raktas.tokenas.reiksmes_dydis > galas){continue;}
		if(strncmp(zodis, raktas.raktazodis, raktas.tokenas.reiksmes_dydis) == 0){
			Tokenas tokenas = raktas.tokenas;
			push_back(Tokenai, &tokenas);
			*indeksas += tokenas.reiksmes_dydis - 1;
			return true;
		}
	}
	return false;
}

bool Tokenizuoti_skaiciu(char* zodis, int* indeksas){
	if(!isdigit(*zodis) && !(*zodis == '-' && isdigit(zodis[1]))){return false;}
	bool ar_trupmeninis = false;
	int j = 1;
	while(isdigit(zodis[j]) || zodis[j] == '.'){
		if(zodis[j] == '.'){
		if(ar_trupmeninis){printf("Klaida: nebuvo tikimasi dvieju tašku skaičiuje\n"); exit(-1);}
		ar_trupmeninis = true;}
		j++;
	}
	Tokenas Sk = {skaicius, zodis, j};
	if(ar_trupmeninis && zodis[j] == 'f'){Sk.tipas = tr_skaicius; j++;}
	else if(ar_trupmeninis){Sk.tipas = dvigubas_sk;}
	push_back(Tokenai, &Sk);
	*indeksas += j - 1;
	return true;
}

bool Tokenizuoti_ident(char* zodis, int* indeksas){
	int j = 0;
	while(isalpha(zodis[j]) || isdigit(zodis[j]) ||  zodis[j] == '_')
	{
		j++;
	}
	if(j == 0){return false;}
	Tokenas ident = {identifikatorius, zodis, j};
	push_back(Tokenai, &ident);
	*indeksas += j - 1;
	return true;
}

void Tokenizuoti(char* tekstas, int dydis)
{
	for(int i = 0; i < dydis; i++)
	{
		if(!Tokenizuoti_palyg(tekstas + i, dydis - i, &i)
		&& !Tokenizuoti_raide(tekstas + i)
		&& !Tokenizuoti_rakt(tekstas + i, dydis - i, &i)
		&& !Tokenizuoti_skaiciu(tekstas + i, &i))
		{
			Tokenizuoti_ident(tekstas + i, &i);
		}
	}
}
