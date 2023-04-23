#ifndef GRILLE_HPP
#define GRILLE_HPP
#include "coord.hpp"
#include <array>

//#include "doctest.h"
struct Case {
public:
    bool brindille;
    int id_termite;
    Case();

    void poseBrindille();
    void enleveBrindille();
    void poseTermite(int idT);
    void enleveTermite();
};

class Grille {
public:
	Grille();
    array<array<Case,tailleGrille>,tailleGrille>getGrille() const ;                          
    void poseBrindille(Coord c);
    void enleveBrindille(Coord c);
    bool contientBrindille(Coord c) const;

    void poseTermite(Coord c, int idT);
    void enleveTermite(Coord c);
    int numeroTermite(Coord c) const;
    bool estVide(Coord c) const;
    bool contientTermite(Coord c) const;
	//ostream& operator<<(ostream& out, Grille g);

private:
    array<array<Case,tailleGrille>,tailleGrille>cases;
};
ostream& operator<<(ostream& out, Grille g);

#endif

