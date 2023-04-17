#include <stdexcept>
#include <iostream>
#include <cassert>

using namespace std;

#define DOCTEST_CONFIG_IMPLEMENT
#include "doctest.h"
#include "grille.hpp"


Grille::Grille(int taille) : tailleGrille(taille) {
    // Initialiser le tableau de cases
    cases = new Case*[tailleGrille];
    for(int i = 0; i < tailleGrille; i++) {
        cases[i] = new Case[tailleGrille];
    }
}

void Grille::poseBrindille(Coord c) {
    if(!estVide(c)) {
        throw std::runtime_error("La case n'est pas vide.");
    }
    cases[c.x][c.y].brindille = true;
}

void Grille::enleveBrindille(Coord c) {
    if(!contientBrindille(c)) {
        throw std::runtime_error("La case ne contient pas de brindille.");
    }
    cases[c.x][c.y].brindille = false;
}

bool Grille::contientBrindille(Coord c) const {
    return cases[c.x][c.y].brindille;
}

void Grille::poseTermite(Coord c, int idT) {
    if(!estVide(c) || contientTermite(c)) {
        throw std::runtime_error("La case n'est pas vide ou contient déjà un termite.");
    }
    cases[c.x][c.y].termite = idT;
}

void Grille::enleveTermite(Coord c) {
    if(!contientTermite(c)) {
        throw std::runtime_error("La case ne contient pas de termite.");
    }
    cases[c.x][c.y].termite = -1;
}

int Grille::numeroTermite(Coord c) const {
    return cases[c.x][c.y].termite;
}

bool Grille::estVide(Coord c) const {
    return !cases[c.x][c.y].brindille && cases[c.x][c.y].termite == -1;
}

bool Grille::contientTermite(Coord c) const {
    return cases[c.x][c.y].termite != -1;
}


void testCase() {
    // Test du constructeur par défaut
    Case c1;
    assert(!c1.brindille); // la case est vide
    assert(c1.termite == -1); // la case ne contient pas de termite

    // Test de la pose d'une brindille
    c1.poseBrindille();
    assert(c1.brindille); // la case contient maintenant une brindille

    // Test de la suppression d'une brindille
    c1.enleveBrindille();
    assert(!c1.brindille); // la case est maintenant vide

    // Test de la pose d'un termite
    c1.poseTermite(3);
    assert(c1.termite == 3); // la case contient maintenant le termite 3

    // Test de la suppression d'un termite
    c1.enleveTermite();
    assert(c1.termite == -1); // la case ne contient plus de termite

}


int main(int argc, const char **argv) {
  doctest::Context context(argc, argv);
 int test_result = context.run();
  if (context.shouldExit()) return test_result;
    
  return 0;
}

