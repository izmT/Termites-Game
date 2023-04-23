#include <stdexcept>
#include <iostream>
#include <array>

using namespace std;

//#define DOCTEST_CONFIG_IMPLEMENT
#include "doctest.h"
#include "coord.hpp"
#include "grille.hpp"
#include "termite.hpp"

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

