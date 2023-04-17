#ifndef GRILLE_HPP
#define GRILLE_HPP

struct Coord {
    int x, y;
    Coord() : x(0), y(0) {}
    Coord(int x_, int y_) : x(x_), y(y_) {}
};

class Case {
public:
    bool brindille = false;
    int termite = -1;

    void poseBrindille();
    void enleveBrindille();
    void poseTermite(int idT);
    void enleveTermite();
};

class Grille {
public:
    Grille(int taille);

    void poseBrindille(Coord c);
    void enleveBrindille(Coord c);
    bool contientBrindille(Coord c) const;

    void poseTermite(Coord c, int idT);
    void enleveTermite(Coord c);
    int numeroTermite(Coord c) const;
    bool estVide(Coord c) const;
    bool contientTermite(Coord c) const;

private:
    Case** cases;
    int tailleGrille;
};

#endif // GRILLE_HPP
