#ifndef TERMITE_HPP
#define TERMITE_HPP

#include "coord.hpp"
#include "grille.hpp"
#include <vector>

using namespace std;
#include "doctest.h"

class Termite{
	public:
		Termite(int idT,Coord coord,Direction direction);
		void toString() const;
		//Direction directionTermite(Termite T) const;
        Direction directionTermite() const;
		//Coord devant(Termite T) const;
        Coord devant() const;
		bool porteBrindille() const;
		void tourneADroite();
		void tourneAGauche();
		void tourneAleat();
	private:
		int num;
		Coord c;
		Direction dir;
		bool brind;
		const float probaTourner = 0.1; // 10%
		const int dureeSablier = 6;
		vector<Termite>T;
};

#endif
