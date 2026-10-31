#include"vektoriai.h"
#include"tokenizuotojas.h"

#ifndef PARSERIS_H
#define PARSERIS_H

typedef struct Reiskinys Reiskinys;
typedef enum  {
	reiskinys,
	reisk_skaicius
} reiskinio_tipas;

struct Reiskinys {
	reiskinio_tipas pirmas_tipas;
	void* pirmas_reisk;
	reiskinio_tipas antras_tipas;
	void* antras_reisk;
};

typedef struct {
	Reiskinys* reiskinys;
} Pabaiga;

Pabaiga* Parsinti(vektorius* Tokenai);

#endif
