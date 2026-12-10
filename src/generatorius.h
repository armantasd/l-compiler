#include"tokenizuotojas.h"
#include"parseris.h"
#include<stdio.h>
#ifndef GENERATORIUS_H
#define GENERATORIUS_H

// typedef struct {
//     int stako_dydis;
//     int kint_el_sk;
// }__attributes__((packed)) Skopas;

void Generuoti(vektorius* teiginiai, FILE* isvesties_failas);
long int Gauti_Skaiciu(Tokenas* tokenas);
double Gauti_Tr_Skaiciu(Tokenas* tokenas);

#endif
