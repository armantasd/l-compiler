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
	{'(', {at_skliaustas, PTR_I_RAIDE, 1}},
	{')', {uzd_skliaustas, PTR_I_RAIDE, 1}},
	{'+', {operatorius, PLIUS, 0}},
	{'-', {operatorius, MINUS, 0}},
	{'*', {operatorius, KART, 1}},
	{'/', {operatorius, DALYB, 1}},
	{'%', {operatorius, MOD, 1}},
	{'=', {lygybe, NULL, 0}}
};

const Raktazodis raktazodziai[] = {
	{"svsk", {svsk, NULL, 4}},
	{"pabaiga", {grizimas, NULL, 7}},
	{"ilgas", {ilgas_tok, NULL, 5}},
	{"bezenklis", {bezenklis_tok, NULL, 9}},
	{"trsk", {trsk_tok, NULL, 4}},
	{"dvigubas", {dvigubas_tok, NULL, 8}},
	{"baitas", {baitas_tok, NULL, 6}},
	{"zodis", {zodis_tok, NULL, 5}}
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
		if(!Tokenizuoti_raide(tekstas + i)
		&& !Tokenizuoti_rakt(tekstas + i, dydis - i, &i)
		&& !Tokenizuoti_skaiciu(tekstas + i, &i))
		{
			Tokenizuoti_ident(tekstas + i, &i);
		}
	}
}
