all: tests
#fichiers objets 
coord.o : coord.cpp coord.hpp 
	g++ -std=c++11 -Wall -c coord.cpp
test.o : coord.hpp
	g++ -std=c++11 -Wall -c test.cpp



#fichier executable
tests: test.o coord.o 
	g++ -o tests test.o coord.o 


clean : 
	rm -f *.o tests
