all: a.out
	@./a.out

a.out: main0.c ObjectManager.o
	@clang -Wall main0.c ObjectManager.o

ObjectManager.o: ObjectManager.c ObjectManager.h
	@clang -Wall -c ObjectManager.c -o ObjectManager.o

clear:
	@rm a.out ObjectManager.o
	@clear