SRC=src
BLD=build
CMPLR=gcc
ASM=nasm
LD=ld
BUILT_CMPL=l

always:
	$(CMPLR) -fpermissive $(SRC)/main.c $(SRC)/vektoriai.c $(SRC)/tokenizuotojas.c $(SRC)/parseris.c $(SRC)/generatorius.c -o  $(CMPL_FLGS) $(BLD)/l

compile:
	$(CMPLR) -fpermissive $(SRC)/main.c $(SRC)/vektoriai.c $(SRC)/tokenizuotojas.c $(SRC)/parseris.c $(SRC)/generatorius.c $(SRC)/genkonst.c $(SRC)/optimizatorius.c -o  $(CMPL_FLGS) $(BLD)/l
	$(BLD)/l $(SRC)/sigma.l $(BLD)/temp.asm
	$(ASM) -felf64 $(BLD)/temp.asm -o $(BLD)/temp.o
	$(LD) $(BLD)/temp.o -o $(BLD)/programa
compile_clean:
	$(CMPLR) -fpermissive $(SRC)/main.c $(SRC)/vektoriai.c $(SRC)/tokenizuotojas.c $(SRC)/parseris.c $(SRC)/generatorius.c $(SRC)/genkonst.c $(SRC)/optimizatorius.c -o  $(CMPL_FLGS) $(BLD)/l
	$(BLD)/l $(SRC)/sigma.l $(BLD)/temp.asm
	$(ASM) -felf64 $(BLD)/temp.asm -o $(BLD)/temp.o
	$(LD) $(BLD)/temp.o -o $(BLD)/programa
	rm $(BLD)/temp.o $(BLD)/temp.asm
install:
	sudo mv $(BLD)/l /usr/bin/l
prog:
	$(BUILT_CMPL) $(SRC)/sigma.l $(BLD)/temp.asm
	$(ASM) -felf64 $(BLD)/temp.asm -o $(BLD)/temp.o
	$(LD) $(BLD)/temp.o -o $(BLD)/programa
clean:
	rm -fr $(BLD)/*
