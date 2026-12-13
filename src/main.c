#include<stdio.h>
#include<stdlib.h>
#include"vektoriai.h"
#include"tokenizuotojas.h"
#include"parseris.h"
#include"generatorius.h"

int main(int argc, char* argv[])
{
	if(argc != 3){
		printf("L COMPILIATORIUS (prototipinė versija)\n");
		printf("Naudojimas: l <ivesties failas> <isvesties failas>\n");
		printf("Autorius: TheStackPointer (Armantas)\n");
		return 0;
	}
	char* failo_loc = argv[1];
	char* isvesties_failo_loc = argv[2];
	FILE* fd = fopen(failo_loc, "r");
	fseek(fd, 0, SEEK_END);
	int failo_dydis = ftell(fd);
	fseek(fd, 0, SEEK_SET);
	char* tekstas = malloc(failo_dydis);
	fread(tekstas, failo_dydis, 1, fd);
	fclose(fd);

	FILE* isv_fd = fopen(isvesties_failo_loc, "w");
	//Tokenizuoti
	Tokenai = Vektorius(sizeof(Tokenas));
	rezervuoti(Tokenai, 1000);
	Tokenizuoti(tekstas, failo_dydis);
	// Tokenas* tokenai = Tokenai->reiksmes;
	// for(int i = 0; i < Tokenai->elementu_sk; i++)
	// {
	// 	printf("Tokeno id: %d\n", i);
	// 	printf("Tokeno tipas: %d\n", tokenai[i].tipas);
	// 	printf("Tokeno reiksme: %p\n", tokenai[i].reiksme);
	// 	printf("Tokeno reiksmes ilgis: %d\n", tokenai[i].reiksmes_dydis);
	// }
	//Parsinti
	vektorius* teiginiai = Parsinti(Tokenai);
	//Generuoti
	Generuoti(teiginiai, isv_fd);
	return 0;
}
