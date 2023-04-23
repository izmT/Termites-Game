all: tests
#fichiers objets 
coord.o : coord.cpp coord.hpp 
	g++ -std=c++11 -Wall -c coord.cpp
grille.o : coord.hpp grille.hpp grille.cpp
	g++ -std=c++11 -Wall -c grille.cpp 
test.o : coord.hpp grille.hpp test.cpp
	g++ -std=c++11 -Wall -c test.cpp

projet.o : coord.hpp grille.hpp projet.cpp
	g++ -std=c++11 -Wall -c projet.cpp

termite.o : coord.hpp grille.hpp termite.cpp 
	g++ -std=c++11 -Wall -c termite.cpp 


#fichier executable
tests: test.o coord.o grille.o termite.o
	g++ -o tests test.o coord.o grille.o termite.o
projet : projet.o  coord.o grille.o 
	g++ projet.o coord.o -o projet


clean : 
	rm -f *.o tests
