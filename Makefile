all: main0 main1 main2 main3 main4 main5 testSuites
	
main0: main0.c ObjectManager.o
	@clang++ -Wall main0.c ObjectManager.o -o main0

main1: main1.c ObjectManager.o
	@clang++ -Wall main1.c ObjectManager.o -o main1

main2: main2.c ObjectManager.o
	@clang++ -Wall main2.c ObjectManager.o -o main2

main3: main3.c ObjectManager.o
	@clang++ -Wall main3.c ObjectManager.o -o main3

main4: main4.c ObjectManager.o
	@clang++ -Wall main4.c ObjectManager.o -o main4

main5: main5.c ObjectManager.o
	@clang++ -Wall main5.c ObjectManager.o -o main5

testSuites: TestSuites.c ObjectManager.c
	@clang -Wall TestSuites.c ObjectManager.c -o testSuites

ObjectManager.o: ObjectManager.c ObjectManager.h
	@clang++ -Wall -c ObjectManager.c -o ObjectManager.o

clear: 
	@rm main0 main1 main2 main3 main4 main5 ObjectManager.o testSuites
	@clear