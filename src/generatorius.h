#include"tokenizuotojas.h"
#include"parseris.h"
#include<stdio.h>
#ifndef GENERATORIUS_H
#define GENERATORIUS_H

void Generuoti(vektorius* teiginiai, FILE* isvesties_failas);
long int Gauti_Skaiciu(Tokenas* tokenas);
double Gauti_Tr_Skaiciu(Tokenas* tokenas);

#endif
