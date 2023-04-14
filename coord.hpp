#include <stdexcept>
#include <iostream>

using namespace std;

#define DOCTEST_CONFIG_IMPLEMENT
#include "doctest.h"



#define tailleGrille 80

class Coord{
    friend ostream& operator<<(ostream &out, Coord &c);
public:
    
    Coord(int ligne, int colonne);
    int getLig()const;
    int getCol()const;
   // ostream& operator<<(ostream &out);
    
    
    
    
private:
   int ligne;
   int colonne;
    
};
