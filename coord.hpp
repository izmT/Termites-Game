#ifndef COORD_HPP
#define COORD_HPP
using namespace std;


#include "doctest.h"

#define tailleGrille 50

enum class Direction{nord_ouest,nord,nord_est,est,sud_est,sud,sud_ouest,ouest};
class Coord{
	public:
		/** Constructeur a partir de deux entiers
		  @param  : deux entiers lig (lignes) et col (colonne)
		**/
		Coord(int lig,int col);
	
		/**Recupere le numero de la ligne(première coordonnee) 
		@return : un entier représentant le numero de la ligne
		**/
		int getLig()const;
	
		/**Recupere le numero de la colonne(deuxieme coordonnee) 
		@return : un entier représentant le numero de la colonne
		**/
		int getCol() const;

	private :
		int ligne;
		int colonne;		
};

/** Cherche la direction situé à droite d'une direction d donnée
	@param : Direction d 
	@return : la direction situé à droite de la direction d donnée
**/
Direction aDroite(Direction d);

/** Cherche la direction situé à gauche d'une direction d donnée
	@param : Direction d 
	@return : la direction situé à gauche de la direction d donnée
**/
Direction aGauche(Direction d);

/** Cherche les coordonnées d'une coordonée c dans une direction d
	@param : Coordonnée c d'un case
	@param : Direction d pour laquelle ont cherche les coordonées
	@return : les coordonnée cherchée à partir de la coordonnée c et dans la direction d
**/
Coord devantCoord(Coord c , Direction d);

#endif
