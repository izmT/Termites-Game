#include "coord.hpp"
#include "grille.hpp"
#include "termite.hpp"
#include <iostream>
using namespace std;

#define DOCTEST_CONFIG_IMPLEMENT
#include "doctest.h"

int main(){
	Grille g = Grille();
	g.poseBrindille(Coord{2,4});
	g.poseBrindille(Coord{15,10});
	g.poseBrindille(Coord{30,25});
	g.poseTermite(Coord{9,23},3);
	g.poseTermite(Coord{18,20},2);
	//cout<<g<<endl;
	return 0;
}