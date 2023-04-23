#include <stdexcept>
#include <iostream>
#include <cassert>
#include <array>

using namespace std;

//#define DOCTEST_CONFIG_IMPLEMENT
//#include "doctest.h"
#include "grille.hpp"


 Case::Case(){
    brindille = false;
    id_termite = -1;
 }

TEST_CASE("Constructeur par défaut") {
    Case c = Case();
    CHECK_FALSE(c.brindille); // la case est vide
    CHECK(c.id_termite == -1); // la case ne contient pas de termite
}

array<array<Case,tailleGrille>,tailleGrille>Grille::getGrille() const{
	return cases;
}                          

Grille::Grille(){
	for(int i = 0; i<tailleGrille; i++){
		for(int j = 0; j<tailleGrille; j++){
			cases[i][j] = Case();
		}
	}
}

void Grille::poseBrindille(Coord c) {
    if(not(estVide(c))) {
        throw std::runtime_error("La case n'est pas vide.");
    }
    cases[c.getLig()][c.getCol()].brindille = true;
}

void Grille::enleveBrindille(Coord c) {
    if(not(contientBrindille(c))) {
        throw std::runtime_error("La case ne contient pas de brindille.");
    }
    cases[c.getLig()][c.getCol()].brindille = false;
}

bool Grille::contientBrindille(Coord c) const {
    return cases[c.getLig()][c.getCol()].brindille;
}

void Grille::poseTermite(Coord c, int idT) {
    if(not(estVide(c)) or contientTermite(c)) {
        throw std::runtime_error("La case n'est pas vide ou contient déjà un termite.");
		//cout<< "t1"<<endl;
    }
	//cout<< "t2  "<<idT<<endl;
    cases[c.getLig()][c.getCol()].id_termite = idT;
	//cout<< "t2  "<<cases[c.getCol()][c.getLig()].id_termite<<endl;
}

void Grille::enleveTermite(Coord c) {
    if(not(contientTermite(c))) {
        throw std::runtime_error("La case ne contient pas de termite.");
    }
    cases[c.getLig()][c.getCol()].id_termite = -1;
}

int Grille::numeroTermite(Coord c) const {
    return cases[c.getLig()][c.getCol()].id_termite;
}

bool Grille::estVide(Coord c) const {
    return not(cases[c.getLig()][c.getCol()].brindille and cases[c.getLig()][c.getCol()].id_termite == -1);
}

bool Grille::contientTermite(Coord c) const {
    return cases[c.getLig()][c.getCol()].id_termite != -1;
}




TEST_CASE("PoseBrindille") {
    Grille g = Grille();
    g.poseBrindille(Coord{5,2});
    CHECK(g.getGrille()[5][2].brindille); // la case contient maintenant une brindille
}
TEST_CASE("EnleveBrindille") {
    Grille g = Grille();
    g.poseBrindille(Coord{5,2});
    CHECK(g.getGrille()[5][2].brindille);
    g.enleveBrindille(Coord{5,2});
    CHECK_FALSE(g.getGrille()[5][2].brindille); // la case est maintenant vide
}
TEST_CASE("PoseTermite") {
    Grille g = Grille();
    g.poseTermite(Coord{2,1},3);
    CHECK(g.getGrille()[2][1].id_termite == 3); // la case contient maintenant le termite 3
	 g.poseTermite(Coord{4,1},3);
	cout<<g;
}
TEST_CASE("EnleveTermite") {
    Grille g = Grille();
    g.poseTermite(Coord{2,1},3);
    CHECK(g.getGrille()[2][1].id_termite == 3);
    g.enleveTermite(Coord{2,1});
    CHECK(g.getGrille()[2][1].id_termite == -1); // la case ne contient plus de termite
}

TEST_CASE("est vide"){
	Grille g = Grille();
	CHECK(g.estVide(Coord{1,1}));
}

ostream& operator<<(ostream& out, Grille g){
	array<array<Case,tailleGrille>,tailleGrille>G = g.getGrille();
	for(int i = 0; i<tailleGrille; i++){
		for(int j = 0; j<tailleGrille; j++){
			if(g.estVide(Coord{i,j})){
				out<<" ";
			}
			if(g.contientTermite(Coord{i,j})){
				out<<" T ";
			}
		}
		out<<endl;
	}
}

//int main(int argc, const char **argv) {
  //doctest::Context context(argc, argv);
 //int test_result = context.run();
  //if (context.shouldExit()) return test_result;
    
  //return 0;
//}


