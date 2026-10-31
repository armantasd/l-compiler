#include"parseris.h"
#include<stdio.h>
#include<stdlib.h>
Reiskinys* Parsinti_reiskini(Tokenas* like_tokenai, int galas)
{
	if(like_tokenai->tipas != at_skliaustas)
	{
		printf("Klaida: Tikimasi skliausto reiškinio pradžioje\n");
		exit(-1);
	}
	int i = 1;
	for(; i < galas; i++)
	{
		if(like_tokenai[i].tipas == uzd_skliaustas)
		{
			break;
		}
	}
	if(i == galas)
	{
		printf("Klaida: Tikimasi skliausto reiškinio pabaigoje\n");
		exit(-1);
	}
	// TO DO: geras parsinimas
	Reiskinys* reiskinys = malloc(sizeof(Reiskinys));
	if(like_tokenai[i - 1].tipas != skaicius)
	{
		printf("Klaida: Tikimasi skaiciaus reiskinyje\n");
		exit(-1);
	}
	reiskinys->pirmas_reisk = like_tokenai + i - 1;
	return reiskinys;
}	

Pabaiga* Parsinti(vektorius* Tokenai)
{
	Tokenas* tokenai = Tokenai->reiksmes;
	for(int i = 0; i < Tokenai->elementu_sk; i++)
	{
		if(tokenai[i].tipas == grizimas)
		{
			Pabaiga* pabaiga = malloc(sizeof(Pabaiga));
			pabaiga->reiskinys = Parsinti_reiskini(tokenai + i + 1, Tokenai->elementu_sk - i);
			return pabaiga;
		}
	}
	printf("Klaida: nera pabaigos\n");
	exit(-1);
}
