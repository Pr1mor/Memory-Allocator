all: main0 main1 main2 main3 main4 main5 testSuites
	
main0: main0.c Obm.o
	@clang++ -Wall main0.c Obm.o -o main0

main1: main1.c Obm.o
	@clang++ -Wall main1.c Obm.o -o main1

main2: main2.c Obm.o
	@clang++ -Wall main2.c Obm.o -o main2

main3: main3.c Obm.o
	@clang++ -Wall main3.c Obm.o -o main3

main4: main4.c Obm.o
	@clang++ -Wall main4.c Obm.o -o main4

main5: main5.c Obm.o
	@clang++ -Wall main5.c Obm.o -o main5

testSuites: TestSuites.c Obm.c
	@clang -Wall TestSuites.c Obm.c -o testSuites

Obm.o: Obm.c ObjectManager.h
	@clang++ -Wall -c Obm.c -o Obm.o

clear: 
	@rm main0 main1 main2 main3 main4 main5 Obm.o testSuites
	@clear