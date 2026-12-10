#include"optimizatorius.h"
#include"parseris.h"
#include<stdlib.h>
#include<stdbool.h>
#include<string.h>

bool ar_nereisk(TokenuTipas tipas){
	return tipas == skaicius || 
		tipas == identifikatorius || 
		tipas == tr_skaicius ||
		tipas == dvigubas_sk;
}
bool ar_optim(TokenuTipas tipas){
	return tipas == skaicius ||
	tipas == tr_skaicius ||
	tipas == dvigubas_sk;
}

void optimizuoti_reiskini(Reiskinys* reiskinys)
{
	TokenuTipas reiskinio_tipas = reiskinys->reiksme->tipas;
	if(ar_nereisk(reiskinio_tipas)){
		return;
	}
	TokenuTipas pirmo_tipas = reiskinys->pirmas_reisk->reiksme->tipas;
	if(!ar_nereisk(pirmo_tipas)){
		optimizuoti_reiskini(reiskinys->pirmas_reisk);
	}
	if((int)reiskinys->reiksme->reiksme == (char*)14 || (int)reiskinys->reiksme->reiksme == (char*)11){
		return;
	}
	TokenuTipas antro_tipas = reiskinys->antras_reisk->reiksme->tipas;
	if(!ar_nereisk(antro_tipas)){
		optimizuoti_reiskini(reiskinys->antras_reisk);
	}
	pirmo_tipas = reiskinys->pirmas_reisk->reiksme->tipas;
	if(ar_optim(pirmo_tipas) && ar_optim(antro_tipas))
	{
		char* rezultatas = 0;
		TokenuTipas tipas;
		if(pirmo_tipas == skaicius || antro_tipas == skaicius){
			if(antro_tipas == skaicius && pirmo_tipas == skaicius){
				long int a = Gauti_Skaiciu(reiskinys->pirmas_reisk->reiksme);
				long int b = Gauti_Skaiciu(reiskinys->antras_reisk->reiksme);
				switch((int)reiskinys->reiksme->reiksme)
				{
					case 0:{a += b; break;}
					case 1:{a -= b; break;}
					case 2:{a *= b; break;}
					case 3:{a /= b; break;}
				}
				rezultatas = (char*)a;
				tipas = skaicius;
			}
			else if(antro_tipas == tr_skaicius || pirmo_tipas == tr_skaicius){
				long int b;
				float a;
				if(pirmo_tipas == skaicius){ 
					b = Gauti_Skaiciu(reiskinys->pirmas_reisk->reiksme);
					a = Gauti_Tr_Skaiciu(reiskinys->antras_reisk->reiksme);
				}
				else {
					b = Gauti_Skaiciu(reiskinys->antras_reisk->reiksme);
					a = Gauti_Tr_Skaiciu(reiskinys->antras_reisk->reiksme);
				}
				switch((int)reiskinys->reiksme->reiksme)
				{
					case 0:{a += b; break;}
					case 1:{a -= b; break;}
					case 2:{a *= b; break;}
					case 3:{a /= b; break;}
				}
				tipas = tr_skaicius;
				memcpy(&rezultatas, &a, sizeof(float));
			}
			else if(antro_tipas == dvigubas_sk || pirmo_tipas == dvigubas_sk){
				long int b;
				double a;
				if(pirmo_tipas == skaicius){ 
					b = Gauti_Skaiciu(reiskinys->pirmas_reisk->reiksme);
					a = Gauti_Tr_Skaiciu(reiskinys->antras_reisk->reiksme);
				}
				else {
					b = Gauti_Skaiciu(reiskinys->antras_reisk->reiksme);
					a = Gauti_Tr_Skaiciu(reiskinys->antras_reisk->reiksme);
				}
				switch((int)reiskinys->reiksme->reiksme)
				{
					case 0:{a += b; break;}
					case 1:{a -= b; break;}
					case 2:{a *= b; break;}
					case 3:{a /= b; break;}
				}
				tipas = dvigubas_sk;
				memcpy(&rezultatas, &a, sizeof(double));
			}
		}
		else if(pirmo_tipas == tr_skaicius && antro_tipas == tr_skaicius){
			float a = Gauti_Tr_Skaiciu(reiskinys->pirmas_reisk->reiksme);
			float b = Gauti_Tr_Skaiciu(reiskinys->antras_reisk->reiksme);
			switch((int)reiskinys->reiksme->reiksme)
			{
				case 0:{a += b; break;}
				case 1:{a -= b; break;}
				case 2:{a *= b; break;}
				case 3:{a /= b; break;}
			}
			memcpy(&rezultatas, &a, sizeof(float));
		}
		else {
			double a = Gauti_Tr_Skaiciu(reiskinys->pirmas_reisk->reiksme);
			double b = Gauti_Tr_Skaiciu(reiskinys->antras_reisk->reiksme);
			switch((int)reiskinys->reiksme->reiksme)
			{
				case 0:{a += b; break;}
				case 1:{a -= b; break;}
				case 2:{a *= b; break;}
				case 3:{a /= b; break;}
			}
			memcpy(&rezultatas, &a, sizeof(double));
		}
		free(reiskinys->pirmas_reisk);
		free(reiskinys->antras_reisk);
		Tokenas* naujas_tok = malloc(sizeof(Tokenas));
		naujas_tok->tipas = tipas;
		naujas_tok->reiksme = rezultatas;
		naujas_tok->reiksmes_dydis = -1;
		reiskinys->reiksme = naujas_tok;
	}
}
int gauti_stacko_alloc_dydi(Teiginys* teig, int galas){
	int dydis = 0;
	int skopai = 0;
	for(int i = 0; i < galas; i++)
	{
		if(teig[i].tipas == kintamojo_dek && skopai == 0)
		{
			Kintamasis* kint = teig[i].reiksme;
			switch(kint->tipas)
			{
				case baitas: case bbaitas: dydis += 1; break;
				case zodis: case bzodis: dydis += 2; break;
				case Svsk: case bsvsk: case trsk: dydis += 4; break;
				case ilgas: case bilgas: case dvigubas: dydis += 8; break;
			}
		}
		else if(teig[i].tipas == at_skopas){skopai++;}
		else if(teig[i].tipas == uzd_skopas){skopai--; if(skopai < 0){return dydis;}}
	}
	return dydis;
}
