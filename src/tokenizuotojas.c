#include"tokenizuotojas.h"
#include"vektoriai.h"
#include<stddef.h>
#include<string.h>
#include<ctype.h>

vektorius* Tokenai;

void Tokenizuoti(char* tekstas, int dydis)
{
	for(int i = 0; i < dydis; i++)
	{
		if(tekstas[i] == ';')
		{
			Tokenas Semi = {semi, NULL, 0};
			push_back(Tokenai, &Semi);
		}
		else if(tekstas[i] == '(')
		{
			Tokenas AtSkliaustas = {at_skliaustas, tekstas + i, 1};
			push_back(Tokenai, &AtSkliaustas);
		}
		else if(tekstas[i] == ')')
		{
			Tokenas UzSkliaustas = {uzd_skliaustas, tekstas + i, 1};
			push_back(Tokenai, &UzSkliaustas);
		}
		else if(strncmp(tekstas + i, "pabaiga", 7) == 0)
		{
			Tokenas Grizimas = {grizimas, NULL, 0};
			push_back(Tokenai, &Grizimas);
		}
		else if(isdigit(tekstas[i]))
		{
			Tokenas Skaicius = {skaicius, tekstas + i, 0};
			int j = 1;
			while(isdigit(tekstas[i + j]))
			{
				j++;
			}
			Skaicius.reiksmes_dydis = j;
			push_back(Tokenai, &Skaicius);
			i += j - 1;
		}
	}
}
