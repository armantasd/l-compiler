#include"generatorius.h"
#include<stdlib.h>
#include<string.h>
#include<stdint.h>

void Generuoti_pabaiga(Pabaiga* pabaigos_jungtis, FILE* isvesties_failas)
{
	fprintf(isvesties_failas, "section .text\n");
	fprintf(isvesties_failas, "global _start\n");
	fprintf(isvesties_failas, "_start: \n");
	//Pradeti kodo generavima cia:
	
	Tokenas* skaiciaus_tok = pabaigos_jungtis->reiskinys->Skaicius;
	char* temp = malloc(skaiciaus_tok->reiksmes_dydis + 1);
	strncpy(temp, skaiciaus_tok->reiksme, skaiciaus_tok->reiksmes_dydis);
	temp[skaiciaus_tok->reiksmes_dydis] = '\0';

	uint8_t skaicius = atoi(temp);

	fprintf(isvesties_failas, "mov rax, 60\n");
	fprintf(isvesties_failas, "mov rdi, %d\n", skaicius);
	fprintf(isvesties_failas, "syscall\n");
}
