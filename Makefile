OPTIONS =-g -Wall -Wextra -pedantic


all: tp9.out

tp9.out: obj/main.o obj/image.o obj/vecteur.o obj/graphe.o 
	$(CXX) $^ -o $@

obj/main.o obj/image.o obj/vecteur.o obj/graphe.o: | obj

obj:
	mkdir -p obj

obj/main.o: src/main.cpp  src/graphe.h src/image.h 
	$(CXX) $(OPTIONS) -c $< -o $@

obj/graphe.o: src/graphe.cpp src/graphe.h src/image.h src/vecteur.h
	$(CXX) $(OPTIONS) -c $< -o $@

obj/vecteur.o: src/vecteur.cpp src/vecteur.h
	$(CXX) $(OPTIONS) -c $< -o $@

obj/image.o: src/image.cpp src/image.h
	$(CXX) $(OPTIONS) -c $< -o $@

clean :
	rm -f obj/* *.out
