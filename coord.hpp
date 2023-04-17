/*#include <stdexcept>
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
    
};    Ce que j'avais fait*/ 

#ifndef COORD_HPP
#define COORD_HPP
using namespace std;

#define DOCTEST_CONFIG_IMPLEMENT
#include "doctest.h"

#define tailleGrille 50

enum class Direction{nord_ouest,nord,nord_est,est,sud_est,sud,sud_ouest,ouest};
class Coord{
	public:
		Coord(int lig,int col);
		int getLig()const;
		int getCol() const;

	private :
		int ligne;
		int colonne;		
};

#endif

