#include <stdexcept>
#include <iostream>
#include <array>
#include <cstdlib>

using namespace std;

//#define DOCTEST_CONFIG_IMPLEMENT
#include "doctest.h"
#include "coord.hpp"
#include "grille.hpp"
#include "termite.hpp"
/*
Termite::Termite(int idT,Coord coord,Direction direction) : num{idT}, c{coord} , dir{direction} {
	brind = false;
}

void Termite::toString(){
	switch(dir){
	case  Direction :: nord ; cout<<"T";
	case  Direction :: sud ; cout<<"|";
	case  Direction :: est ; cout<<"-|" ;
	case  Direction :: ouest ; cout<<"|-" ;
	case  Direction :: nord_ouest ; cout<<"/-";
	case  Direction :: nord_est ; cout<<"-\/" ;
	case  Direction :: nord_ouest ; cout<<"/-";
	case  Direction :: sud_ouest ; cout<<"\-";
	case  Direction :: sud_est ; cout<<"-/" ;
	}
}

TEST_CASE("toString"){
	Termite t = Termite(3,Coord{24,7},Direction::nord);
	ostringstream term ;
	term<<t.toString();
	CHECK(term.str() == "T");
}

*/

Termite::Termite(int idT, Coord coord, Direction direction)
  : num(idT), c(coord), dir(direction), brind(false) {}

void Termite::toString() const {
  std::cout << "Termite " << num << " en (" << c.getLig() << ", " << c.getCol() << ") direction : ";
  switch (dir) {
    case Direction::nord:
      std::cout << "nord";
      break;
    case Direction::sud:
      std::cout << "sud";
      break;
    case Direction::est:
      std::cout << "est";
      break;
    case Direction::ouest:
      std::cout << "ouest";
      break;
  }
  std::cout << std::endl;
}

Direction Termite::directionTermite(Termite T) const{
	return T.dir;
}

Coord Termite::devant(Termite T) const{
	Coord c;
	switch(T.dir){
		case Direction::nord:
			c = {T.c.getLig()-1,T.c.getCol()};
			break;
		case Direction::sud:
			c = {T.c.getLig()+1,T.c.getCol()};
			break;
		case Direction::est:
			c = {T.c.getLig(),T.c.getCol()-1};
			break;
		case Direction::ouest:
			c = {T.c.getLig(),T.c.getCol()+1};
			break;
	}
	return c;
}

bool Termite::porteBrindille(Termite T) const{
	return T.brind;
}

void Termite::tourneADroite(Termite T){
	switch(T.dir){
		case Direction::nord:
			T.dir = Direction::ouest;
			break;
		case Direction::sud:
			T.dir = est;
			break;
		case est:
			T.dir = Direction::nord;
			break;
		case ouest:
			T.dir = sud;
			break;
	}
}

void Termite::tourneAGauche(Termite T){
	switch(T.dir){
		case Direction::nord:
			T.dir = Direction::est;
			break;
		case Direction::sud:
			T.dir = Direction::ouest;
			break;
		case est:
			T.dir = sud;
			break;
		case ouest:
			T.dir = nord;
			break;
	}
}

void Termite::tourneAleat(Termite T){
	float alea = ((float) rand() / RAND_MAX);
	if (alea < probaTourner){
		tourneADroite(T);
	}
	else if (alea < 2*probaTourner){
		tourneAGauche(T);
	}
}

