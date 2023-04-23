#include <stdexcept>
#include <iostream>
#include <sstream>

using namespace std;

//#define DOCTEST_CONFIG_IMPLEMENT
//#include "doctest.h"
#include "coord.hpp"



Coord::Coord(int ligne, int colonne):ligne(ligne),colonne(colonne){
    if(ligne>=tailleGrille or colonne>=tailleGrille or ligne<0 or colonne<0){
        throw invalid_argument("Coordonnées invalides.");
    }
}

//TEST le constructeur Coord
TEST_CASE("Coordonnées constructeur") {
	Coord c = Coord(2,6);
	CHECK(c.getLig() == 2);
	CHECK(c.getCol() == 6);
	CHECK_THROWS(Coord(-5,4));
}

int Coord::getLig() const{
    return ligne;                            
}

TEST_CASE("num ligne") {
    CHECK(Coord(24,45).getLig()== 24);
    CHECK(Coord(0,0).getLig()== 0);
    
}

int Coord::getCol()const{
    return colonne; 
}


TEST_CASE("num colonne") {
    CHECK(Coord{24,40}.getCol()== 40);
    CHECK(Coord{0,0}.getCol()== 0);
    
}

ostream& operator<<(ostream &out, Coord c){
    out<<"("<<c.getLig()<<","<<c.getCol()<<")";
    return out;
}

TEST_CASE("Operateur << pour coord"){
	ostringstream c ;
	c<<Coord(25,12);
	CHECK(c.str() == "(25,12)");
}
bool operator==(Coord c,Coord b){
    return (c.getCol() == b.getCol() and b.getLig() == b.getLig());
}

TEST_CASE("Operateur =="){
	CHECK(Coord(25,6)==Coord(25,6));
	CHECK_FALSE(Coord(0,6)==Coord(6,0));
}

ostream& operator<<(ostream &out , Direction d){
	switch(d){
		case Direction :: nord_ouest : out<<"nord_ouest";break;
		case Direction :: nord : out<<"nord";break; 
		case Direction :: nord_est : out<<"nord_est";break;
		case Direction :: est : out<<"est";break;
		case Direction :: sud_est : out<<"sud_est";break;
		case Direction :: sud : out<<"sud";break;
		case Direction :: sud_ouest : out<<"sud_ouest";break;
		case Direction :: ouest : out<<"ouest";break;
		default : out<<"direction inconnue ! ";
	}
	return out;
}

TEST_CASE("Operateur << pour direction"){
	ostringstream d ;
	d<<Direction::nord;
	CHECK(d.str() == "nord");

	d.str(""); //remet la chaine de caractère à zéro pour tester d'autre cas
	d<<Direction::nord_ouest;
	CHECK(d.str() == "nord_ouest");

	d.str("");
	d<<Direction::nord_est;
	CHECK(d.str() == "nord_est");

	d.str("");
	d<<Direction::est;
	CHECK(d.str() == "est");

	d.str("");
	d<<Direction::sud_est;
	CHECK(d.str() == "sud_est");

	d.str("");
	d<<Direction::sud;
	CHECK(d.str() == "sud");

	d.str("");
	d<<Direction::sud_ouest;
	CHECK(d.str() == "sud_ouest");

	d.str("");
	d<<Direction::ouest;
	CHECK(d.str() == "ouest");
}

Direction aGauche(Direction d){
	switch(d){
		case Direction :: nord_ouest :  return Direction :: ouest  ;
		case Direction :: nord : return Direction :: nord_ouest ; 
		case Direction :: nord_est : return Direction :: nord ;
		case Direction :: est : return Direction :: nord_est ;
		case Direction :: sud_est : return Direction :: est ;
		case Direction :: sud : return Direction :: sud_est ;
		case Direction :: sud_ouest : return Direction :: sud ;
		case Direction :: ouest : return Direction :: sud_ouest ;
	}
}

TEST_CASE("direction aGauche"){
	CHECK(aGauche(Direction::nord_ouest) == Direction :: ouest);
	CHECK(aGauche(Direction::nord) == Direction :: nord_ouest);
	CHECK(aGauche(Direction::nord_est) == Direction :: nord);
	CHECK(aGauche(Direction::est) == Direction :: nord_est);
	CHECK(aGauche(Direction::sud_est)==Direction :: est);
	CHECK(aGauche(Direction::sud)==Direction :: sud_est);
	CHECK(aGauche(Direction::sud_ouest)==Direction :: sud);
	CHECK(aGauche(Direction::ouest)==Direction :: sud_ouest);
	//Test si l'on tourne 8 fois à gauche, on revient sur la direction initiale
	Direction dir;
	for(int i = 0 ; i<8;i++){
		dir = Direction(i);
		for(int j = 1 ; j<=8 ; j++){
			dir = aGauche(dir);
		}
		CHECK(dir == Direction(i));
	}
}

Direction aDroite(Direction d){
	switch(d){
		case Direction :: nord_ouest :  return Direction :: nord  ;
		case Direction :: nord : return Direction :: nord_est ; 
		case Direction :: nord_est : return Direction :: est ;
		case Direction :: est : return Direction :: sud_est ;
		case Direction :: sud_est : return Direction :: sud ;
		case Direction :: sud : return Direction :: sud_ouest ;
		case Direction :: sud_ouest : return Direction :: ouest ;
		case Direction :: ouest : return Direction :: nord_ouest ;
	}
}

TEST_CASE("direction aDroite"){
	CHECK(aDroite(Direction::nord_ouest) == Direction :: nord);
	CHECK(aDroite(Direction::nord) == Direction :: nord_est);
	CHECK(aDroite(Direction::nord_est) == Direction :: est);
	CHECK(aDroite(Direction::est) == Direction :: sud_est);
	CHECK(aDroite(Direction::sud_est)==Direction :: sud);
	CHECK(aDroite(Direction::sud)==Direction :: sud_ouest);
	CHECK(aDroite(Direction::sud_ouest)==Direction :: ouest);
	CHECK(aDroite(Direction::ouest)==Direction :: nord_ouest);
	//Test si l'on tourne 8 fois à droite, on revient sur la direction initiale
		Direction dir;
	for(int i = 0 ; i<8;i++){
		dir = Direction(i);
		for(int j = 1 ; j<=8 ; j++){
			dir = aDroite(dir);
		}
		CHECK(dir == Direction(i));
	}

	//test si on tourne à gauche puis à droite on revient sur la direction initiale et inversement
	Direction d;
	for(int i=0;i<8;i++){
		//on tourne à gauche puis à droite
		d = aGauche(Direction(i));
		d = aDroite(d);
		CHECK(d == Direction(i)); 

		//on tourne à droite puis à gauche
		d = aDroite(Direction(i));
		d = aGauche(d);
		CHECK(d == Direction(i));
		
	}
	
}

Coord devantCoord(Coord c , Direction d){
	switch(d){
		case Direction :: nord_ouest : return Coord(c.getLig()-1,c.getCol()-1);
		case Direction :: nord : return Coord(c.getLig()-1,c.getCol()) ; 
		case Direction :: nord_est : return Coord(c.getLig()-1,c.getCol()+1);
		case Direction :: est : return Coord(c.getLig(),c.getCol()+1) ;
		case Direction :: sud_est : return Coord(c.getLig()+1,c.getCol()+1);
		case Direction :: sud : return Coord(c.getLig()+1,c.getCol()) ;
		case Direction :: sud_ouest : return Coord(c.getLig()+1,c.getCol()-1) ;
		case Direction :: ouest : return Coord(c.getLig(),c.getCol()-1) ;
	}
}

TEST_CASE("devantCoord"){
	//Test toute les directions sur une coordonnées entourée de case de chaque côté
	CHECK(devantCoord(Coord{10,5},Direction::nord) == Coord{9,5});
	CHECK(devantCoord(Coord{10,5},Direction::sud)== Coord{11,5});
	CHECK(devantCoord(Coord{10,5},Direction::est)== Coord{10,6});
	CHECK(devantCoord(Coord{10,5},Direction::ouest)== Coord{10,4});
	CHECK(devantCoord(Coord{10,5},Direction::nord_est)== Coord{9,6});
	CHECK(devantCoord(Coord{10,5},Direction::nord_ouest)== Coord{9,4});
	CHECK(devantCoord(Coord{10,5},Direction::sud_est)== Coord{11,6});
	CHECK(devantCoord(Coord{10,5},Direction::sud_ouest)== Coord{11,4});
	
	//coin en haut à gauche
	CHECK_THROWS(devantCoord(Coord{0,0},Direction::ouest)); 
	CHECK_THROWS(devantCoord(Coord{0,0},Direction::nord));
	//coin en bas à gauche
	CHECK_THROWS(devantCoord(Coord{49,0},Direction::ouest)); 
	CHECK_THROWS(devantCoord(Coord{49,0},Direction::sud));
	//coin en haut à droite
	CHECK_THROWS(devantCoord(Coord{0,49},Direction::est)); 
	CHECK_THROWS(devantCoord(Coord{0,49},Direction::nord));
	//coin en bas à droite
	CHECK_THROWS(devantCoord(Coord{49,49},Direction::est)); 
	CHECK_THROWS(devantCoord(Coord{49,49},Direction::sud));
}

//int main(int argc, const char **argv) {
  //doctest::Context context(argc, argv);
  //cout<<Coord(20,30)<<endl;
 //int test_result = context.run();
  //if (context.shouldExit()) return test_result;
    
  //return 0;
//}

