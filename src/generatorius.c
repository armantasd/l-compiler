#include"generatorius.h"
#include"optimizatorius.h"
#include"genkonst.h"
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
void Generuoti_kint_prisk(Teiginys* teiginys, FILE* isvesties_failas);
void Generuoti_Teiginius(Teiginys* teig, int dydis, FILE* isvesties_failas, int* skopai);
void Generuoti_jei_teig(Teiginys* teig, int dydis, FILE* isvesties_failas, int pabaigos_zyme);

int indeksas = 0;
static int stackas = 0;
static vektorius* kintamieji;
vektorius* ciklo_zymes;
vektorius* kitas_zymes;
int jei_zymes = 0;
int kol_zymes = 0;

void Generuoti(vektorius* teiginiai, FILE* isvesties_failas){
	kintamieji = Vektorius(sizeof(Kintamasis*));
	ciklo_zymes = Vektorius(sizeof(int));
	kitas_zymes = Vektorius(sizeof(int));
	rezervuoti(kintamieji, 100);
	//printf("------------- GENERATORIAUS ŽINUTĖS--------------\n");
	fprintf(isvesties_failas, "section .text\n");
	fprintf(isvesties_failas, "global _start\n");
	fprintf(isvesties_failas, "_start: \n");
	fprintf(isvesties_failas, "mov rbp, rsp\n");
	// Kintamuju alokacija:
	Teiginys* teig = teiginiai->reiksmes;
	int stako_dydis = gauti_stacko_alloc_dydi(teig, teiginiai->elementu_sk);
	if(stako_dydis != 0){fprintf(isvesties_failas, "sub rsp, %d\n", stako_dydis);};
	//Pradeti kodo generavima cia:
	int skopai = 0;
	Generuoti_Teiginius(teig, teiginiai->elementu_sk, isvesties_failas, &skopai);
}

void Generuoti_Teiginius(Teiginys* teig, int dydis, FILE* isvesties_failas, int* skopai){
	for(; indeksas < dydis; indeksas++)
	{
		switch(teig[indeksas].tipas){
			case pabaiga: Generuoti_pabaiga(teig + indeksas, isvesties_failas); break;
			case kintamojo_dek: Generuoti_kintamaji(teig + indeksas, isvesties_failas); break;
			case kintamojo_prisk: Generuoti_kint_prisk(teig + indeksas, isvesties_failas); break;
			case at_skopas: Generuoti_Skopa(teig, dydis, isvesties_failas, skopai); break;
			case jei_teig: Generuoti_jei_teig(teig, dydis, isvesties_failas, -1); break;
			case kol_dar_teig: Generuoti_kol_dar_teig(teig, dydis, isvesties_failas, -1, -1); break;
			case daryk_teig: Generuoti_daryk_teig(teig, dydis, isvesties_failas); break;
			case kol_teig: Generuoti_kol_teig(teig, dydis, isvesties_failas); break;
			case kitaip_jei_teig:
			case kitaip_teig: printf("Klaida: nesitikima 'kitaip' arba 'kitaip jei', be pagrindinio 'jei'\n"); exit(-1);
			case istrukti_teig: Generuoti_istrukt_teig(isvesties_failas); break;
			case kitas_teig: Generuoti_kitas_teig(isvesties_failas); break;
			case uzd_skopas: {*skopai -= 1;
			if(*skopai < 0){printf("Klaida: nebuvo tikimasi papildomo '}'\n"); exit(-1);}
			return;}
		}
	}
}
//Galime su juo generuoti tik vienini teigini, t.y. teiginiai nepriklausoma nuo kitu.
void Generuoti_Teigini(Teiginys* teiginys, FILE* isvesties_failas){
	switch(teiginys->tipas){
		case pabaiga: Generuoti_pabaiga(teiginys, isvesties_failas); break;
		case kintamojo_dek: Generuoti_kintamaji(teiginys, isvesties_failas); break;
		case kintamojo_prisk: Generuoti_kint_prisk(teiginys, isvesties_failas); break;
		default:
			printf("Klaida: buvo tiketasi vieninio teiginio\n");
			exit(-1);
	}
}

void Generuoti_kitas_teig(FILE* isvesties_failas){
	int* reiksmes = kitas_zymes->reiksmes;
	int ciklo_zyme = reiksmes[kitas_zymes->elementu_sk - 1];
	fprintf(isvesties_failas, "jmp .kol%d\n", ciklo_zyme);
}

void Generuoti_istrukt_teig(FILE* isvesties_failas){
	int* reiksmes = ciklo_zymes->reiksmes;
	int ciklo_zyme = reiksmes[ciklo_zymes->elementu_sk - 1];
	fprintf(isvesties_failas, "jmp .kol%d\n", ciklo_zyme);
}

void Generuoti_kol_teig(Teiginys* teig, int dydis, FILE* isvesties_failas){
	Teiginys* teiginys = teig + indeksas;
	kol_ciklas* ciklo_strukt = teiginys->reiksme;
	int stako_dydis = gauti_stacko_alloc_dydi(teig + indeksas + 1, dydis - indeksas - 1);
	int kintamuju_skaicius = kintamieji->elementu_sk;
	if(ciklo_strukt->pirmas_teig != NULL){stako_dydis += gauti_stacko_alloc_dydi(ciklo_strukt->pirmas_teig, 1);}
	if(stako_dydis != 0){fprintf(isvesties_failas, "sub rsp, %d\n", stako_dydis);}
	if(ciklo_strukt->pirmas_teig != NULL){Generuoti_Teigini(ciklo_strukt->pirmas_teig, isvesties_failas);}
	fprintf(isvesties_failas, ".kol%d: \n", kol_zymes);
	int ciklo_zyme = kol_zymes;
	kol_zymes++;
	Kintamojo_tipas tipas = Generuoti_reiskini(ciklo_strukt->salyga, isvesties_failas);
	if(tipas != baitas){KonvertuotiTipa(tipas, baitas, true, isvesties_failas);}
	fprintf(isvesties_failas, "cmp al, 0\nje .kol%d\n", kol_zymes);
	int pabaigos_zyme = kol_zymes;
	push_back(ciklo_zymes, &pabaigos_zyme);
	kol_zymes++;
	int kitas_zyme = kol_zymes;
	push_back(kitas_zymes, &kitas_zyme);
	kol_zymes++;
	if((teiginys + 1)->tipas != at_skopas){printf("Klaida: buvo tikimasi skopo po 'kol dar'\n"); exit(-1);}
	int skopai = 1;
	indeksas += 2;
	Generuoti_Teiginius(teig, dydis, isvesties_failas, &skopai);
	fprintf(isvesties_failas, ".kol%d:\n", kitas_zyme);
	if(ciklo_strukt->antras_teig != NULL){Generuoti_Teigini(ciklo_strukt->antras_teig, isvesties_failas);}
	fprintf(isvesties_failas, "jmp .kol%d\n", ciklo_zyme);
	fprintf(isvesties_failas, ".kol%d: \n", pabaigos_zyme);
	pop(ciklo_zymes, NULL);
	pop(kitas_zymes, NULL);
	if(stako_dydis != 0){kintamieji->elementu_sk = kintamuju_skaicius; fprintf(isvesties_failas, "add rsp, %d\n", stako_dydis);}
}

void Generuoti_daryk_teig(Teiginys* teig, int dydis, FILE* isvesties_failas){
	int stako_dydis = gauti_stacko_alloc_dydi(teig + indeksas + 2, dydis - indeksas - 2);
	int kintamuju_skaicius = kintamieji->elementu_sk;
	if(stako_dydis != 0){fprintf(isvesties_failas, "sub rsp, %d\n", stako_dydis);}
	fprintf(isvesties_failas, ".kol%d: \n", kol_zymes);
	int ciklo_zyme = kol_zymes;
	kol_zymes++;
	int pabaigos_zyme = kol_zymes;
	kol_zymes++;
	push_back(ciklo_zymes, &pabaigos_zyme);
	push_back(kitas_zymes, &ciklo_zyme);
	Teiginys* teiginys = teig + indeksas;
	if((teiginys + 1)->tipas != at_skopas){printf("Klaida: buvo tikimasi skopo po 'kitaip'\n"); exit(-1);}
	int skopai = 1;
	indeksas += 2;
	Generuoti_Teiginius(teig, dydis, isvesties_failas, &skopai);
	teiginys = teig + indeksas;
	if((teiginys + 1)->tipas != kol_dar_teig){printf("Klaida: buvo tikimasi 'kol dar' po daryk {}\n"); exit(-1);}
	indeksas++;
	Generuoti_kol_dar_teig(teig, dydis, isvesties_failas, ciklo_zyme, pabaigos_zyme);
	if(stako_dydis != 0){kintamieji->elementu_sk = kintamuju_skaicius; fprintf(isvesties_failas, "add rsp, %d\n", stako_dydis);}
}

void Generuoti_kol_dar_teig(Teiginys* teig, int dydis, FILE* isvesties_failas, int ciklo_zyme, int pabaigos_zyme){
	bool ar_daryk = true;
	int stako_dydis;
	int kintamuju_skaicius;
	if(ciklo_zyme == -1){
	stako_dydis = gauti_stacko_alloc_dydi(teig + indeksas + 2, dydis - indeksas - 2);
	kintamuju_skaicius = kintamieji->elementu_sk;
	if(stako_dydis != 0){fprintf(isvesties_failas, "sub rsp, %d\n", stako_dydis);}
	fprintf(isvesties_failas, ".kol%d: \n", kol_zymes);
	ciklo_zyme = kol_zymes;
	kol_zymes++;
	ar_daryk = false;}
	Teiginys* teiginys = teig + indeksas;
	Kintamojo_tipas tipas = Generuoti_reiskini(teiginys->reiksme, isvesties_failas);
	if(tipas != baitas){KonvertuotiTipa(tipas, baitas, true, isvesties_failas);}
	if(!ar_daryk){
	pabaigos_zyme = kol_zymes;
	fprintf(isvesties_failas, "cmp al, 0\nje .kol%d\n", pabaigos_zyme);
	kol_zymes++;
	push_back(ciklo_zymes, &pabaigos_zyme);
	push_back(kitas_zymes, &ciklo_zyme);
	if((teiginys + 1)->tipas != at_skopas){printf("Klaida: buvo tikimasi skopo po 'kol dar'\n"); exit(-1);}
	int skopai = 1;
	indeksas += 2;
	Generuoti_Teiginius(teig, dydis, isvesties_failas, &skopai);}
	fprintf(isvesties_failas, "jmp .kol%d\n", ciklo_zyme);
	fprintf(isvesties_failas, ".kol%d: \n", pabaigos_zyme);
	pop(ciklo_zymes, NULL);
	pop(kitas_zymes, NULL);
	if(!ar_daryk && stako_dydis != 0){kintamieji->elementu_sk = kintamuju_skaicius; fprintf(isvesties_failas, "add rsp, %d\n", kintamuju_skaicius);}
}

void Generuoti_jei_teig(Teiginys* teig, int dydis, FILE* isvesties_failas, int pabaigos_zyme){
	Teiginys* teiginys = teig + indeksas;
	Kintamojo_tipas tipas = Generuoti_reiskini(teiginys->reiksme, isvesties_failas);
	if(tipas != baitas){KonvertuotiTipa(tipas, baitas, true, isvesties_failas);}
	fprintf(isvesties_failas, "cmp al, 0\nje .jei%d\n", jei_zymes);
	int dabartine_zyme = jei_zymes;
	jei_zymes++;
	if((teiginys + 1)->tipas != at_skopas){printf("Klaida: buvo tikimasi skopo po 'jei'\n"); exit(-1);}
	int skopai = 0;
	indeksas++;
	Generuoti_Skopa(teig, dydis, isvesties_failas, &skopai);
	teiginys = teig + indeksas;
	if((teiginys + 1)->tipas == kitaip_jei_teig || (teiginys + 1)->tipas == kitaip_teig){
		if(pabaigos_zyme == -1){
			fprintf(isvesties_failas, "jmp .jei%d\n", jei_zymes);
			int pabaigos_zym = jei_zymes;
			jei_zymes++;
			fprintf(isvesties_failas, ".jei%d: \n", dabartine_zyme);
			indeksas++;
			if((teiginys + 1)->tipas == kitaip_jei_teig){Generuoti_jei_teig(teig, dydis, isvesties_failas, pabaigos_zym);}
			else{Generuoti_kitaip_teig(teig, dydis, isvesties_failas);}
			fprintf(isvesties_failas, ".jei%d: \n", pabaigos_zym);
		}
		else {
			fprintf(isvesties_failas, "jmp .jei%d\n", pabaigos_zyme);
			fprintf(isvesties_failas, ".jei%d: \n", dabartine_zyme);
			indeksas++;
			if((teiginys + 1)->tipas == kitaip_jei_teig){Generuoti_jei_teig(teig, dydis, isvesties_failas, pabaigos_zyme);}
			else{Generuoti_kitaip_teig(teig, dydis, isvesties_failas);}
		}
	}
	else{
		fprintf(isvesties_failas, ".jei%d: \n", dabartine_zyme);
	}
}

void Generuoti_kitaip_teig(Teiginys* teig, int dydis, FILE* isvesties_failas){
	Teiginys* teiginys = teig + indeksas;
	if((teiginys + 1)->tipas != at_skopas){printf("Klaida: buvo tikimasi skopo po 'kitaip'\n"); exit(-1);}
	int skopai = 0;
	indeksas++;
	Generuoti_Skopa(teig, dydis, isvesties_failas, &skopai);
}

void Generuoti_Skopa(Teiginys* teig, int dydis, FILE* isvesties_failas, int* skopai){
	int stako_dydis = gauti_stacko_alloc_dydi(teig + indeksas + 1, dydis - indeksas - 1);
	int kintamuju_skaicius = kintamieji->elementu_sk;
	if(stako_dydis != 0){fprintf(isvesties_failas, "sub rsp, %d\n", stako_dydis);}
	*skopai += 1;
	indeksas++;
	Generuoti_Teiginius(teig, dydis, isvesties_failas, skopai);
	if(stako_dydis != 0){fprintf(isvesties_failas, "add rsp, %d\n", stako_dydis);}
	kintamieji->elementu_sk = kintamuju_skaicius;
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
	case baitas: case bbaitas: dydis = 1; break;
	case zodis: case bzodis: dydis = 2; break;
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
void Generuoti_kint_prisk(Teiginys* teiginys, FILE* isvesties_failas){
	Kintamasis* kintamasis = teiginys->reiksme;
	Kintamasis** kintamuju_ptr = kintamieji->reiksmes;
	for(int i = 0; i < kintamieji->elementu_sk; i++){
		Tokenas* identas = kintamuju_ptr[i]->identas;
		if(identas->reiksmes_dydis == kintamasis->identas->reiksmes_dydis && strncmp(identas->reiksme, kintamasis->identas->reiksme, identas->reiksmes_dydis) == 0){
			kintamasis->pos = kintamuju_ptr[i]->pos;
			kintamasis->tipas = kintamuju_ptr[i]->tipas;
			Generuoti_priskirima(kintamasis, isvesties_failas);
			return;
		}
	}
	printf("Klaida: nerastas kintamasis %s\n", kintamasis->identas->reiksme);
	exit(-1);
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
		fprintf(isvesties_failas, "movq xmm0, rax\n");
		return dvigubas;
	}
	else if(reisk_tipas == identifikatorius){
		Kintamasis** kintamuju_ptr = kintamieji->reiksmes;
		int i = 0;
		for(; i < kintamieji->elementu_sk; i++){
			Tokenas* identas = kintamuju_ptr[i]->identas;
			if(identas->reiksmes_dydis == reiskinys->reiksme->reiksmes_dydis && strncmp(identas->reiksme, reiskinys->reiksme->reiksme, identas->reiksmes_dydis) == 0){
				switch(kintamuju_ptr[i]->tipas){
					case baitas: case bbaitas: fprintf(isvesties_failas, "mov al, BYTE [rbp - %d]\n", kintamuju_ptr[i]->pos); break;
					case zodis: case bzodis: fprintf(isvesties_failas, "mov ax, WORD [rbp - %d]\n", kintamuju_ptr[i]->pos + 1); break;
					case Svsk: case bsvsk: fprintf(isvesties_failas, "mov eax, DWORD [rbp - %d]\n", kintamuju_ptr[i]->pos + 3); break;
					case ilgas: case bilgas: fprintf(isvesties_failas, "mov rax, QWORD[rbp - %d]\n", kintamuju_ptr[i]->pos + 7); break;
					case trsk: fprintf(isvesties_failas, "movss xmm0, DWORD[rbp - %d]\n", kintamuju_ptr[i]->pos + 3); break;
					case dvigubas: fprintf(isvesties_failas, "movsd xmm0, QWORD[rbp - %d]\n", kintamuju_ptr[i]->pos + 7); break;
				}
				return kintamuju_ptr[i]->tipas;
			}
		}
		if(i == kintamieji->elementu_sk){
			printf("Klaida: nerastas kintamasis %s\n", reiskinys->reiksme->reiksme);
			exit(-1);
		}
	}
	else if(reisk_tipas == at_skliaustas){
		Kintamojo_tipas konv_tipas = reiskinys->reiksme->reiksmes_dydis;
		Kintamojo_tipas gautas_tipas = Generuoti_reiskini(reiskinys->pirmas_reisk, isvesties_failas);
		KonvertuotiTipa(gautas_tipas, konv_tipas, true, isvesties_failas);
		return konv_tipas;
	}
	
	Kintamojo_tipas pirmo_reisk_tipas;
	Kintamojo_tipas antro_reisk_tipas;
	pirmo_reisk_tipas = Generuoti_reiskini(reiskinys->pirmas_reisk, isvesties_failas);
	if((int)reiskinys->reiksme->reiksme == (char*)14 || (int)reiskinys->reiksme->reiksme == (char*)11){
		const char* operacija = Operaciju_matrica[pirmo_reisk_tipas][(int)reiskinys->reiksme->reiksme];
		if(*operacija == '\0'){
			printf("Klaida: negalima operacija %d su tipu %d", pirmo_reisk_tipas, (int)reiskinys->reiksme->reiksme);
			exit(-1);
		}
		fprintf(isvesties_failas, operacija);
		return pirmo_reisk_tipas;
	}
	TokenuTipas antro_tok_tipas = reiskinys->antras_reisk->reiksme->tipas;
	if(antro_tok_tipas != skaicius && antro_tok_tipas != tr_skaicius && antro_tok_tipas != dvigubas_sk && antro_tok_tipas != identifikatorius){
		fprintf(isvesties_failas, "push rax\nmovq rax, xmm0\npush rax\n");
		antro_reisk_tipas = Generuoti_reiskini(reiskinys->antras_reisk, isvesties_failas);
		fprintf(isvesties_failas, "mov rbx, rax\nmovq xmm1, xmm0\n");
		fprintf(isvesties_failas, "pop rax\nmovq xmm0, rax\npop rax\n");
	}
	else {
		Reiskinys* antras_reisk = reiskinys->antras_reisk;
		if(antro_tok_tipas == skaicius){
			fprintf(isvesties_failas, "mov rbx, %ld\n", Gauti_Skaiciu(antras_reisk->reiksme));
			antro_reisk_tipas = ilgas;
		}
		else if(antro_tok_tipas == tr_skaicius){
			float trskaic = Gauti_Tr_Skaiciu(reiskinys->antras_reisk->reiksme);
			fprintf(isvesties_failas, "mov ebx, %d\n", *((int*)&trskaic));
			fprintf(isvesties_failas, "movd xmm1, ebx\n");
			antro_reisk_tipas = trsk;
		}
		else if(antro_tok_tipas == dvigubas_sk){
			double trskaic = Gauti_Tr_Skaiciu(reiskinys->antras_reisk->reiksme);
			fprintf(isvesties_failas, "mov rbx, %ld\n", *((long*)&trskaic));
			fprintf(isvesties_failas, "movq xmm1, rbx\n");
			antro_reisk_tipas = dvigubas;
		}
		else if(antro_tok_tipas == identifikatorius){
			Kintamasis** kintamuju_ptr = kintamieji->reiksmes;
			for(int i = 0; i < kintamieji->elementu_sk; i++){
				Tokenas* identas = kintamuju_ptr[i]->identas;
				if(identas->reiksmes_dydis == antras_reisk->reiksme->reiksmes_dydis && strncmp(identas->reiksme, antras_reisk->reiksme->reiksme, identas->reiksmes_dydis) == 0){
					switch(kintamuju_ptr[i]->tipas){
						case baitas: case bbaitas: fprintf(isvesties_failas, "mov bl, BYTE [rbp - %d]\n", kintamuju_ptr[i]->pos); break;
						case zodis: case bzodis: fprintf(isvesties_failas, "mov bx, WORD [rbp - %d]\n", kintamuju_ptr[i]->pos + 1); break;
						case Svsk: case bsvsk: fprintf(isvesties_failas, "mov ebx, DWORD [rbp - %d]\n", kintamuju_ptr[i]->pos + 3); break;
						case ilgas: case bilgas: fprintf(isvesties_failas, "mov rbx, QWORD[rbp - %d]\n", kintamuju_ptr[i]->pos + 7); break;
						case trsk: fprintf(isvesties_failas, "movss xmm1, DWORD[rbp - %d]\n", kintamuju_ptr[i]->pos + 3); break;
						case dvigubas: fprintf(isvesties_failas, "movsd xmm1, QWORD[rbp - %d]\n", kintamuju_ptr[i]->pos + 7); break;
					}
					antro_reisk_tipas = kintamuju_ptr[i]->tipas;
				}
			}
		}
	}
	Kintamojo_tipas reiskinio_tipas = Isspresti_kint_nesut(pirmo_reisk_tipas, antro_reisk_tipas, isvesties_failas);
	const char* operacija = Operaciju_matrica[reiskinio_tipas][(int)reiskinys->reiksme->reiksme];
	if(*operacija == '\0'){
		printf("Klaida: negalima operacija %d su tipu %d", reiskinio_tipas, (int)reiskinys->reiksme->reiksme);
		exit(-1);
	}
	if((int)reiskinys->reiksme->reiksme >= LYGU && (int)reiskinys->reiksme->reiksme <= NE){
		reiskinio_tipas = baitas;
	}
	fprintf(isvesties_failas, operacija);
	return reiskinio_tipas;
}

Kintamojo_tipas Isspresti_kint_nesut(Kintamojo_tipas pirmas, Kintamojo_tipas antras, FILE* isvesties_failas) {
	if(pirmas == antras){return pirmas;}
	if(pirmas > antras){KonvertuotiTipa(antras, pirmas, false, isvesties_failas); return pirmas;}
	else {KonvertuotiTipa(pirmas, antras, true, isvesties_failas); return antras;}
}

void Generuoti_priskirima(Kintamasis* kintamasis, FILE* isvesties_failas){
	optimizuoti_reiskini(kintamasis->reiksme);
	TokenuTipas tipas = kintamasis->reiksme->reiksme->tipas;
	Kintamojo_tipas kint_tipas = kintamasis->tipas;
	Kintamojo_tipas reisk_tipas;
	if(tipas == skaicius || tipas == tr_skaicius || tipas == dvigubas_sk){
		switch(kint_tipas){
			case baitas:
			case bbaitas:{
				uint8_t reiks;
				if(kintamasis->reiksme->reiksme->tipas == skaicius){reiks = (uint8_t)Gauti_Skaiciu(kintamasis->reiksme->reiksme);}
				else {reiks = (int)Gauti_Tr_Skaiciu(kintamasis->reiksme->reiksme);}
				fprintf(isvesties_failas, "mov BYTE[rbp - %d], %d\n", kintamasis->pos, (int)reiks);
				break;}
			case zodis:
			case bzodis:{
				uint16_t reiks;
				if(kintamasis->reiksme->reiksme->tipas == skaicius){reiks = (unsigned char)Gauti_Skaiciu(kintamasis->reiksme->reiksme);}
				else {reiks = (int)Gauti_Tr_Skaiciu(kintamasis->reiksme->reiksme);}
				fprintf(isvesties_failas, "mov WORD[rbp - %d], %d\n", kintamasis->pos + 1, (int)reiks);
				break;}
			case Svsk:
			case bsvsk:{
				int reiks;
				if(kintamasis->reiksme->reiksme->tipas == skaicius){reiks = Gauti_Skaiciu(kintamasis->reiksme->reiksme);}
				else {reiks = (int)Gauti_Tr_Skaiciu(kintamasis->reiksme->reiksme);}
				fprintf(isvesties_failas, "mov DWORD[rbp - %d], %d\n", kintamasis->pos + 3, reiks);
				break;}
			case ilgas:
			case bilgas:{
				long reiks;
				if(kintamasis->reiksme->reiksme->tipas == skaicius){reiks = Gauti_Skaiciu(kintamasis->reiksme->reiksme);}
				else {reiks = (long)Gauti_Tr_Skaiciu(kintamasis->reiksme->reiksme);}
				fprintf(isvesties_failas, "mov QWORD[rbp - %d], %ld\n", kintamasis->pos + 7, reiks);
				break;}
			case trsk:{
				float reiks;
				if(kintamasis->reiksme->reiksme->tipas == skaicius){reiks = (float)Gauti_Skaiciu(kintamasis->reiksme->reiksme);}
				else {reiks = (float)Gauti_Tr_Skaiciu(kintamasis->reiksme->reiksme);}
				fprintf(isvesties_failas, "mov DWORD[rbp - %d], %d\n", kintamasis->pos + 3, *((int*)&reiks));
				break;
			}
			case dvigubas: {
				double reiks;
				if(kintamasis->reiksme->reiksme->tipas == skaicius){reiks = (double)Gauti_Skaiciu(kintamasis->reiksme->reiksme);}
				else {reiks = Gauti_Tr_Skaiciu(kintamasis->reiksme->reiksme);}
				fprintf(isvesties_failas, "mov QWORD[rbp - %d], %ld\n", kintamasis->pos + 7, *((long*)&reiks));
				break;
			}
		}
	}
	else{
		reisk_tipas = Generuoti_reiskini(kintamasis->reiksme, isvesties_failas);
		KonvertuotiTipa(reisk_tipas, kint_tipas, true, isvesties_failas);
		switch(kint_tipas){
			case baitas:
			case bbaitas:
				fprintf(isvesties_failas, "mov BYTE [rbp - %d], al\n", kintamasis->pos);
				break;
			case zodis:
			case bzodis:
				fprintf(isvesties_failas, "mov WORD [rbp - %d], ax\n", kintamasis->pos + 1);
				break;
			case Svsk:
			case bsvsk:
				fprintf(isvesties_failas, "mov DWORD [rbp - %d], eax\n", kintamasis->pos + 3);
				break;
			case ilgas:
			case bilgas:
				fprintf(isvesties_failas, "mov QWORD [rbp - %d], eax\n", kintamasis->pos + 7);
				break;
			case trsk: fprintf(isvesties_failas, "movss DWORD [rbp - %d], xmm0\n", kintamasis->pos + 3); break;
			case dvigubas: fprintf(isvesties_failas, "movsd QWORD [rbp - %d], xmm0\n", kintamasis->pos + 7); break;
		}
	}
}
//Pirma i antra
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
