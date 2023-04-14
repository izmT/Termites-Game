#include <stdexcept>
#include <iostream>


using namespace std;

#define DOCTEST_CONFIG_IMPLEMENT
#include "doctest.h"
#include "coord.hpp"

//Constructeur

Coord::Coord(int ligne, int colonne):ligne(ligne),colonne(colonne){
    if(ligne>=tailleGrille or colonne>=tailleGrille or ligne<0 or colonne<0){
        throw invalid_argument("Invalid syntax.");
    }
}
    
    
//TEST le constructeur Coord
TEST_CASE("Coordonnées") {
try{ 
    Coord(tailleGrille,90);
    CHECK(false);
}
 catch(exception e){CHECK (true);}
try{ 
    Coord(0,0);
    CHECK(true);
}
 catch(exception e){CHECK (false);}
}
    
    
int Coord::getLig() const{
    return this ->ligne;                              //pointeur récupère directe le num de la ligne
}

TEST_CASE("num ligne") {
    CHECK(Coord(24,50).getLig()== 24);
    CHECK(Coord(0,0).getLig()== 0);
    
}

    
int Coord::getCol()const{
    return this ->colonne;                              //pointeur récupère directe le num de la colonne
}

TEST_CASE("num colonne") {
    CHECK(Coord(24,50).getCol()== 50);
    CHECK(Coord(0,0).getCol()== 0);
    
}

ostream& operator<<(ostream &out, Coord c){
    out<<"("<<c.getLig()<<","<<c.getCol()<<")";
    return out;
}


int main(int argc, const char **argv) {
  doctest::Context context(argc, argv);
  cout<<Coord(20,30)<<endl;
 int test_result = context.run();
  if (context.shouldExit()) return test_result;
    
  return 0;
}