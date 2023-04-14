CXX=g++
CXXFLAGS= -Wall -std=c++11
LDFLAGS=
EXEC_FILES= Pharmacie-main

all: Pharmacie-main
# RÃ¨gle gÃ©nÃ©rique pour fabriquer un .o a partir d'un .cpp
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

Pharmacie-main:Medicament.o Pharmacie-main.o Prescription.o
	$(CXX) $(LDFLAGS) -o $@ $^
 
tests: test.o coord.o termite.o grille.o jeu.o
−−−−−→g++ -o tests test.o coord.o termite.o grille.o jeu.o

Pharmacie-main.o: Pharmacie-main.cpp Medicament.hpp Prescription.hpp 
Medicament.o: Medicament.cpp Medicament.hpp
Prescription.o:Prescription.cpp Prescription.hpp

clean:
	rm -f *.o $(EXEC_FILES)