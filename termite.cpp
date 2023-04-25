#include <stdexcept>
#include <iostream>
#include <array>
#include <sstream>
#include <cstdlib>
#include<ctime>
using namespace std;

//#define DOCTEST_CONFIG_IMPLEMENT
#include "doctest.h"
#include "coord.hpp"
#include "grille.hpp"
#include "termite.hpp"

Termite::Termite(int idT,Coord coord,Direction direction) : num{idT}, c{coord} , dir{direction},brind{false} {}

void Termite::toString() const{
	switch(dir){
		case  Direction :: nord : cout<<"T";break;
		case  Direction :: sud : cout<<"|";break;
		case  Direction :: est : cout<<"-|" ;break;
		case  Direction :: ouest : cout<<"|-" ;break;
		case  Direction :: nord_ouest : cout<<"/-";break;
		case  Direction :: nord_est : cout<<"-\\" ;break;
		case  Direction :: sud_ouest : cout<<"\\-";break;
		case  Direction :: sud_est : cout<<"-/" ;break;
	}
	cout<<endl;
}


Direction Termite::directionTermite() const{
    return dir;
}


TEST_CASE("direction termite"){
	Termite termite_1 = Termite(1,Coord{5,18},Direction :: nord_ouest);
	Termite termite_2 = Termite(2,Coord{12,7},Direction :: sud_ouest);
	Termite termite_3 = Termite(3,Coord{29,0},Direction :: ouest);
	Termite termite_4 = Termite(4,Coord{1,15},Direction :: est);
	CHECK(termite_1.directionTermite() == Direction :: nord_ouest);
	CHECK(termite_2.directionTermite() == Direction :: sud_ouest);
	CHECK(termite_3.directionTermite() == Direction :: ouest);
	CHECK(termite_4.directionTermite() == Direction :: est);
}

Coord Termite::devant() const{
	return devantCoord(c , dir);
}

TEST_CASE("coordonnée devant termite"){
	Termite termite_1 = Termite(1,Coord(10,5),Direction :: nord_ouest);
	Termite termite_2 = Termite(2,Coord(0,0),Direction :: nord);
	Termite termite_3 = Termite(3,Coord(tailleGrille-1,0),Direction :: ouest);
	Termite termite_4 = Termite(4,Coord(0,tailleGrille-1),Direction :: nord);
	Termite termite_5 = Termite(4,Coord(tailleGrille-1,tailleGrille-1),Direction :: est);
	//Termite en milieu de la grille
	CHECK(termite_1.devant().getCol() == 9);
    CHECK(termite_1.devant().getLig() == 4);

	//termite dans le coin en haut à gauche
	CHECK_THROWS(termite_2.devant()); 
	//termite dans le coin en bas à gauche
	CHECK_THROWS(termite_3.devant());
	//termite dans le coin en haut à droite
	CHECK_THROWS(termite_4.devant()); 
	//termite dans le coin en bas à droite
	CHECK_THROWS(termite_5.devant()); 
}


bool Termite::porteBrindille() const{
	return brind;
}

void Termite::tourneADroite(){
	dir = aDroite(dir);
}

void Termite::tourneAGauche(){
	dir = aGauche(dir);
}

void Termite::tourneAleat(){
	srand(time(NULL));
	float alea = (double)rand()/RAND_MAX; //donne un nombre décimale compris entre 0 et 1
	if (alea < probaTourner){
		tourneADroite();
	}
	else if (alea < 2*probaTourner){
		tourneAGauche();
	}
}

// NOUVELLES FONCTIONS 
/*
bool laVoieEstLibre(const Grille& g, const Termite& T) {
    Coord coord = T.devant();
    return g.estVide(coord);
}

bool brindilleEnFace(const Grille& g, const Termite& T) {
    Coord coord = T.devant();
    return g.contientBrindille(coord);
}

void chargeBrindille(Grille& g, Termite& T) {
    if (!T.porteBrindille() && brindilleEnFace(g, T)) {
        T.prendBrindille();
        g.enleveBrindille(T.devant());
    }
}

void avanceTermite(Grille& g, Termite& T) {
    if (laVoieEstLibre(g, T)) {
        g.enleveTermite(T.coordonnee());
        Coord coord = T.devant();
        T.setCoord(coord);
        g.poseTermite(coord, T.numTermite());
    }
}



int voisinsLibres(const Grille& g, const Termite& T){
    int libre = 0;
    Coord coords[] = {{T.c.x-1, T.c.y}, {T.c.x+1, T.c.y}, {T.c.x, T.c.y-1}, {T.c.x, T.c.y+1}};
    for (int i = 0; i < 4; i++){
        if(g.estVide(coords[i])) libre++;
    }
    return libre;
}

void avance(Grille& g, Termite& T) {
    if (T.porteBrindille()) {
        g.poseBrindille(T.devant());
        T.dechargeBrindille();
    }
    else if (g.contientBrindille(T.devant())) {
        T.chargeBrindille();
        g.enleveBrindille(T.devant());
    }
    else {
        T.avance();
    }
}

void marcheAleatoire(Grille& g, Termite& T) {
    Direction nouvelle_direction = T.directionAleatoire();
    Coord coord = T.devant(nouvelle_direction);
    if (g.estVide(coord)) {
        g.enleveTermite(T.coordonnee());
        T.setDirection(nouvelle_direction);
        T.setCoord(coord);
        g.poseTermite(coord, T.numTermite());
    }
}

*/



