#include"generatorius.h"
#include"optimizatorius.h"
#include<stdlib.h>
#include<string.h>
#include<stdint.h>

void Generuoti_pabaiga(Teiginys* teiginys, FILE* isvesties_failas);
void Generuoti_kintamaji(Teiginys* teiginys, FILE* isvesties_failas);
Kintamojo_tipas Generuoti_reiskini(Reiskinys* reiskinys, FILE* isvesties_failas);
Kintamojo_tipas Isspresti_kint_nesut(Kintamojo_tipas pirmas, Kintamojo_tipas antras, FILE* isvesties_failas);
Kintamojo_tipas TokenoTipasIKintamojoTipas(TokenuTipas tipas);
void KonvertuotiTipa(Kintamojo_tipas pirmas, Kintamojo_tipas antras, bool ar_a_reg, FILE* isvesties_failas);
void Generuoti_priskirima(Kintamasis* kintamasis, FILE* isvesties_failas);

static int stackas = 0;
static vektorius* kintamieji;

const Operacijos svsk_operacijos[] = {{sudetis, "add eax, ebx\n"}, {atimtis, "sub eax, ebx\n"}, {daugyba, "imul ebx\n"}, {dalyba, "idiv ebx\n"}};
const Operacijos ilgas_operacijos[] = {{sudetis, "add rax, rbx\n"}, {atimtis, "sub rax, rbx\n"}, {daugyba, "imul rbx\n"}, {dalyba, "idiv rbx\n"}};
const Operacijos bsvsk_operacijos[] = {{sudetis, "add eax, ebx\n"}, {atimtis, "sub eax, ebx\n"}, {daugyba, "mul ebx\n"}, {dalyba, "div ebx\n"}};
const Operacijos bilgas_operacijos[] = {{sudetis, "add rax, rbx\n"}, {atimtis, "sub rax, rbx\n"}, {daugyba, "mul rbx\n"}, {dalyba, "div rbx\n"}};
const Operacijos trsk_operacijos[] = {{sudetis, "addss xmm0, xmm1\n"}, {atimtis, "subss xmm0, xmm1\n"}, {daugyba, "mulss xmm0, xmm1\n"}, {dalyba, "divss xmm0, xmm1\n"}};
const Operacijos dvigubas_sk_operacijos[] = {{sudetis, "addsd xmm0, xmm1\n"}, {atimtis, "subsd xmm0, xmm1\n"}, {daugyba, "mulsd xmm0, xmm1\n"}, {dalyba, "divsd xmm0, xmm1\n"}};

const char* vertimu_matrica_a[][6] = {
	{"", "", "movsx rax, eax\n", "movsx rax, eax\n", "cvtsi2ss xmm0, eax\n", "cvtsi2sd xmm0, eax\n"},
	{"", "", "movzx rax, eax\n", "movzx rax, eax\n", "cvtsi2ss xmm0, eax\n", "cvtsi2sd xmm0, eax\n"},
	{"", "", "", "", "cvtsi2ss xmm0, rax\n", "cvtsi2sd xmm0, rax\n"},
	{"", "", "", "", "cvtsi2ss xmm0, rax\n", "cvtsi2sd xmm0, rax\n"},
	{"cvttss2si eax, xmm0\n", "cvttss2si eax, xmm0\n", "cvttss2si rax, xmm0\n", "cvttss2si rax, xmm0\n", "", "cvtss2sd xmm0, xmm0\n"},
	{"cvttsd2si eax, xmm0\n", "cvttsd2si eax, xmm0\n", "cvttsd2si rax, xmm0\n", "cvttsd2si rax, xmm0\n", "cvtsd2ss xmm0, xmm0\n", ""}
};

const char* vertimu_matrica_b[][6] = {
	{"", "", "movsx rbx, ebx\n", "movsx rbx, ebx\n", "cvtsi2ss xmm1, ebx\n", "cvtsi2sd xmm1, ebx\n"},
	{"", "", "movzx rbx, ebx\n", "movzx rbx, ebx\n", "cvtsi2ss xmm1, ebx\n", "cvtsi2sd xmm1, ebx\n"},
	{"", "", "", "", "cvtsi2ss xmm1, rbx\n", "cvtsi2sd xmm1, rbx\n"},
	{"", "", "", "", "cvtsi2ss xmm1, rbx\n", "cvtsi2sd xmm1, rbx\n"},
	{"cvttss2si ebx, xmm1\n", "cvttss2si ebx, xmm1\n", "cvttss2si rbx, xmm1\n", "cvttss2si rbx, xmm1\n", "", "cvtss2sd xmm1, xmm1\n"},
	{"cvttsd2si ebx, xmm1\n", "cvttsd2si ebx, xmm1\n", "cvttsd2si rbx, xmm1\n", "cvttsd2si rbx, xmm1\n", "cvtsd2ss xmm1, xmm1\n", ""}
};

void Generuoti(vektorius* teiginiai, FILE* isvesties_failas)
{
	kintamieji = Vektorius(sizeof(Kintamasis*));
	rezervuoti(kintamieji, 100);
	//printf("------------- GENERATORIAUS ŽINUTĖS--------------\n");
	fprintf(isvesties_failas, "section .text\n");
	fprintf(isvesties_failas, "global _start\n");
	fprintf(isvesties_failas, "_start: \n");
	fprintf(isvesties_failas, "mov rbp, rsp\n");
	// Kintamuju alokacija:
	fprintf(isvesties_failas, "sub rsp, %d\n", gauti_stacko_alloc_dydi(teiginiai));
	//Pradeti kodo generavima cia:
	Teiginys* teig = teiginiai->reiksmes;
	for(int i = 0; i < teiginiai->elementu_sk; i++)
	{
		if(teig[i].tipas == pabaiga)
		{
			Generuoti_pabaiga(teig + i, isvesties_failas);
		}
		else if(teig[i].tipas == kintamojo_dek)
		{
			Generuoti_kintamaji(teig + i, isvesties_failas);
		}
	}
}

void Generuoti_pabaiga(Teiginys* teiginys, FILE* isvesties_failas)
{
	Pabaiga* pabaigos_jungtis = teiginys->reiksme;
	optimizuoti_reiskini(pabaigos_jungtis->reiskinys);
	Generuoti_reiskini(pabaigos_jungtis->reiskinys, isvesties_failas);	
	fprintf(isvesties_failas, "movzx rdi, al\n");
	fprintf(isvesties_failas, "mov rax, 60\n");
	fprintf(isvesties_failas, "syscall\n");
}
void Generuoti_kintamaji(Teiginys* teiginys, FILE* isvesties_failas)
{
	Kintamasis* kintamasis = teiginys->reiksme;
	int dydis = 0;
	switch(kintamasis->tipas){
	case Svsk: case bsvsk: case trsk: dydis = 4; break;
	case ilgas: case bilgas: case dvigubas: dydis = 8; break;}
	kintamasis->pos = stackas;
	stackas += dydis;
	if(kintamasis->reiksme != NULL)
	{
		Generuoti_priskirima(kintamasis, isvesties_failas);
	}
	push_back(kintamieji, &kintamasis);
}

long int Gauti_Skaiciu(Tokenas* tokenas)
{
	if(tokenas->tipas != skaicius){
		printf("Klaida: tikimasis tokenas turi buti sveikas skaičius\n");
		exit(-1);
	}
	if(tokenas->reiksmes_dydis == -1){
		return (long int)tokenas->reiksme;
	}
	char* temp = malloc(tokenas->reiksmes_dydis + 1);
	strncpy(temp, tokenas->reiksme, tokenas->reiksmes_dydis);
	temp[tokenas->reiksmes_dydis] = '\0';
	long int skaicius = atol(temp);
	free(temp);
	return skaicius;
}
double Gauti_Tr_Skaiciu(Tokenas* tokenas){
	if(tokenas->tipas != tr_skaicius && tokenas->tipas != dvigubas_sk){
			printf("Klaida: tikimasis tokenas turi buti trupmeninis skaičius, gautas tokenas %d\n", tokenas->tipas);
			exit(-1);
	}
	if(tokenas->reiksmes_dydis == -1){
		double rezultatas;
		memcpy(&rezultatas, &tokenas->reiksme, sizeof(double));
		return rezultatas;
	}
	char* temp = malloc(tokenas->reiksmes_dydis + 1);
	strncpy(temp, tokenas->reiksme, tokenas->reiksmes_dydis);
	temp[tokenas->reiksmes_dydis] = '\0';
	double tr_skaicius = atof(temp);
	free(temp);
	return tr_skaicius;
}

Kintamojo_tipas Generuoti_reiskini(Reiskinys* reiskinys, FILE* isvesties_failas)
{
	TokenuTipas reisk_tipas = reiskinys->reiksme->tipas;
	if(reisk_tipas == skaicius){
		fprintf(isvesties_failas, "mov rax, %ld\n", Gauti_Skaiciu(reiskinys->reiksme));
		return ilgas;
	}
	else if(reisk_tipas == tr_skaicius){
		float trskaic = Gauti_Tr_Skaiciu(reiskinys->reiksme);
		fprintf(isvesties_failas, "mov eax, %d\n", *((int*)&trskaic));
		fprintf(isvesties_failas, "movd xmm0, eax\n");
		return trsk;
	}
	else if(reisk_tipas == dvigubas_sk){
		double trskaic = Gauti_Tr_Skaiciu(reiskinys->reiksme);
		fprintf(isvesties_failas, "mov rax, %ld\n", *((long*)&trskaic));
		fprintf(isvesties_failas, "movd xmm0, rax\n");
		return dvigubas;
	}
	else if(reisk_tipas == identifikatorius){
		Kintamasis** kintamuju_ptr = kintamieji->reiksmes;
		for(int i = 0; i < kintamieji->elementu_sk; i++){
			Tokenas* identas = kintamuju_ptr[i]->identas;
			if(identas->reiksmes_dydis == reiskinys->reiksme->reiksmes_dydis && strncmp(identas->reiksme, reiskinys->reiksme->reiksme, identas->reiksmes_dydis) == 0){
				switch(kintamuju_ptr[i]->tipas){
					case Svsk: case bsvsk: fprintf(isvesties_failas, "movzx rax, DWORD [rbp - %d]\n", kintamuju_ptr[i]->pos); break;
					case ilgas: case bilgas: fprintf(isvesties_failas, "mov rax, QWORD[rbp - %d]\n", kintamuju_ptr[i]->pos); break;
					case trsk: fprintf(isvesties_failas, "movss xmm0, DWORD[rbp - %d]\n", kintamuju_ptr[i]->pos); break;
					case dvigubas: fprintf(isvesties_failas, "movsd xmm0, DWORD[rbp - %d]\n", kintamuju_ptr[i]->pos); break;
				}
				return kintamuju_ptr[i]->tipas;
			}
		}
	}
	Kintamojo_tipas pirmo_reisk_tipas;
	Kintamojo_tipas antro_reisk_tipas;
	TokenuTipas antro_tok_tipas = reiskinys->antras_reisk->reiksme->tipas;
	pirmo_reisk_tipas = Generuoti_reiskini(reiskinys->pirmas_reisk, isvesties_failas);
	if(antro_tok_tipas != skaicius && antro_tok_tipas != tr_skaicius && antro_tok_tipas != dvigubas_sk && antro_tok_tipas != identifikatorius){
		fprintf(isvesties_failas, "push rax\n");
		antro_reisk_tipas = Generuoti_reiskini(reiskinys->antras_reisk, isvesties_failas);
		fprintf(isvesties_failas, "mov rbx, rax\n");
		fprintf(isvesties_failas, "pop rax\n");
	}
	else {
		Reiskinys* antras_reisk = reiskinys->antras_reisk;
		if(antro_tok_tipas == skaicius){
			fprintf(isvesties_failas, "mov rbx, %ld\n", Gauti_Skaiciu(antras_reisk->reiksme));
			antro_reisk_tipas = ilgas;
		}
		else if(antro_tok_tipas == tr_skaicius){
			fprintf(isvesties_failas, "movss xmm1, %f\n", Gauti_Tr_Skaiciu(antras_reisk->reiksme));
			antro_reisk_tipas = trsk;
		}
		else if(antro_tok_tipas == dvigubas_sk){
			fprintf(isvesties_failas, "movsd xmm1, %lf\n", Gauti_Tr_Skaiciu(antras_reisk->reiksme));
			antro_reisk_tipas = dvigubas;
		}
		else if(antro_tok_tipas == identifikatorius){
			Kintamasis** kintamuju_ptr = kintamieji->reiksmes;
			for(int i = 0; i < kintamieji->elementu_sk; i++){
				Tokenas* identas = kintamuju_ptr[i]->identas;
				if(identas->reiksmes_dydis == antras_reisk->reiksme->reiksmes_dydis && strncmp(identas->reiksme, antras_reisk->reiksme->reiksme, identas->reiksmes_dydis) == 0){
					switch(kintamuju_ptr[i]->tipas){
						case Svsk: case bsvsk: fprintf(isvesties_failas, "movzx rbx, DWORD [rbp - %d]\n", kintamuju_ptr[i]->pos); break;
						case ilgas: case bilgas: fprintf(isvesties_failas, "mov rbx, QWORD[rbp - %d]\n", kintamuju_ptr[i]->pos); break;
						case trsk: fprintf(isvesties_failas, "movss xmm1, DWORD[rbp - %d]\n", kintamuju_ptr[i]->pos); break;
						case dvigubas: fprintf(isvesties_failas, "movsd xmm1, DWORD[rbp - %d]\n", kintamuju_ptr[i]->pos); break;
					}
					antro_reisk_tipas = kintamuju_ptr[i]->tipas;
				}
			}
		}
	}
	Kintamojo_tipas reiskinio_tipas = Isspresti_kint_nesut(pirmo_reisk_tipas, antro_reisk_tipas, isvesties_failas);
	switch(reiskinio_tipas){
		case Svsk:fprintf(isvesties_failas, svsk_operacijos[(int)reiskinys->reiksme->reiksme].tekstas);break;
		case ilgas:fprintf(isvesties_failas, ilgas_operacijos[(int)reiskinys->reiksme->reiksme].tekstas);break;
		case bsvsk:fprintf(isvesties_failas, bsvsk_operacijos[(int)reiskinys->reiksme->reiksme].tekstas);break;
		case bilgas:fprintf(isvesties_failas, bilgas_operacijos[(int)reiskinys->reiksme->reiksme].tekstas);break;
		case trsk:fprintf(isvesties_failas, trsk_operacijos[(int)reiskinys->reiksme->reiksme].tekstas);break;
		case dvigubas:fprintf(isvesties_failas, trsk_operacijos[(int)reiskinys->reiksme->reiksme].tekstas);break;
	}
}

Kintamojo_tipas Isspresti_kint_nesut(Kintamojo_tipas pirmas, Kintamojo_tipas antras, FILE* isvesties_failas) {
	if(pirmas == antras){return pirmas;}
	if(pirmas > antras){KonvertuotiTipa(antras, pirmas, true, isvesties_failas); return pirmas;}
	else {KonvertuotiTipa(pirmas, antras, false, isvesties_failas); return antras;}
}

void Generuoti_priskirima(Kintamasis* kintamasis, FILE* isvesties_failas){
	optimizuoti_reiskini(kintamasis->reiksme);
	TokenuTipas tipas = kintamasis->reiksme->reiksme->tipas;
	Kintamojo_tipas kint_tipas = kintamasis->tipas;
	Kintamojo_tipas reisk_tipas;
	if(tipas == skaicius || tipas == tr_skaicius || tipas == dvigubas_sk){
		switch(kint_tipas){
			case Svsk:
			case bsvsk:{
				int reiks;
				if(kintamasis->reiksme->reiksme->tipas == skaicius){reiks = Gauti_Skaiciu(kintamasis->reiksme->reiksme);}
				else {reiks = (int)Gauti_Tr_Skaiciu(kintamasis->reiksme->reiksme);}
				fprintf(isvesties_failas, "mov DWORD[rbp - %d], %d\n", kintamasis->pos, reiks);
				break;}
			case ilgas:
			case bilgas:{
				long reiks;
				if(kintamasis->reiksme->reiksme->tipas == skaicius){reiks = Gauti_Skaiciu(kintamasis->reiksme->reiksme);}
				else {reiks = (long)Gauti_Tr_Skaiciu(kintamasis->reiksme->reiksme);}
				fprintf(isvesties_failas, "mov DWORD[rbp - %d], %ld\n", kintamasis->pos, reiks);
				break;}
			case trsk:{
				float reiks;
				if(kintamasis->reiksme->reiksme->tipas == skaicius){reiks = (float)Gauti_Skaiciu(kintamasis->reiksme->reiksme);}
				else {reiks = (float)Gauti_Tr_Skaiciu(kintamasis->reiksme->reiksme);}
				fprintf(isvesties_failas, "mov DWORD[rbp - %d], %d\n", kintamasis->pos, *((int*)&reiks));
				break;
			}
			case dvigubas: {
				double reiks;
				if(kintamasis->reiksme->reiksme->tipas == skaicius){reiks = (double)Gauti_Skaiciu(kintamasis->reiksme->reiksme);}
				else {reiks = Gauti_Tr_Skaiciu(kintamasis->reiksme->reiksme);}
				fprintf(isvesties_failas, "mov QWORD[rbp - %d], %ld\n", kintamasis->pos, *((long*)&reiks));
				break;
			}
		}
	}
	else{
		reisk_tipas = Generuoti_reiskini(kintamasis->reiksme, isvesties_failas);
		KonvertuotiTipa(reisk_tipas, kint_tipas, true, isvesties_failas);
		switch(kint_tipas){
			case Svsk:
			case bsvsk:
				fprintf(isvesties_failas, "mov DWORD [rbp - %d], eax\n", kintamasis->pos);
				break;
			case ilgas:
			case bilgas:
				fprintf(isvesties_failas, "mov QWORD [rbp - %d], eax\n", kintamasis->pos);
				break;
			case trsk: fprintf(isvesties_failas, "movss DWORD [rbp - %d], xmm0\n", kintamasis->pos); break;
			case dvigubas: fprintf(isvesties_failas, "movsd QWORD [rbp - %d], xmm0\n", kintamasis->pos); break;
		}
	}
}

void KonvertuotiTipa(Kintamojo_tipas pirmas, Kintamojo_tipas antras, bool ar_a_reg, FILE* isvesties_failas){
	if(ar_a_reg){
		const char* konv = vertimu_matrica_a[pirmas][antras];
		fprintf(isvesties_failas, konv);
	}
	else {
		const char* konv = vertimu_matrica_b[pirmas][antras];
		fprintf(isvesties_failas, konv);
	}
}

Kintamojo_tipas TokenoTipasIKintamojoTipas(TokenuTipas tipas){
	if(tipas == skaicius){return Svsk;}
	else if(tipas == trsk_tok){return trsk;}
	else if(tipas == dvigubas_tok){return dvigubas;}
}
