//jeu.h  Lars Clausen,Luca Gubelmann V2
#ifndef JEU_H
#define JEU_H
#include <iostream>
#include <vector>
#include "mobile.h"
#include "chaine.h"
#include "message.h"
#include "tools.h"

class Jeu;
bool parseConfigFile(const std::string& filename, Jeu& jeu);
std::vector<std::string>cleanFile(
                        std::ifstream& file, std::string& scoreLine);

bool createParticule(const std::string& partData, Jeu& jeu);
bool createFaiseur(const std::string& fasData, Jeu& jeu);
bool createChaine(const std::string& chaineData, Jeu& jeu);


struct FaiseurElement {
    Faiseur* faiseur;
    size_t elementIndex;
};
struct ChaineElement {
    S2d* articulation;
    size_t elementIndex;
};

class GridCell {
private:
    bool empty;
    std::vector<FaiseurElement> faiseurElements;

public:
    GridCell() : empty(true) {}
    ~GridCell() { clear(); }
    bool isEmpty() const { return empty; }
    void setEmpty(bool value) { empty = value; }
    void addFaiseurElement(FaiseurElement faiseurElement);

    void clear();
    const std::vector<FaiseurElement>&getFaiseurs()const{return faiseurElements;}
    std::vector<FaiseurElement>& getFaiseursRef() { return faiseurElements; }
};

class Grid{
private:
    int nbRows, nbCols;
    double cellSize;
    S2d origin;
    std::vector<std::vector<GridCell>> cells;
    void clearProcessedInCell(GridCell& cell);
public:
    Grid(int rows, int cols, double size,const S2d& topleft);
    ~Grid() { clear(); }
    void clear();
    void addFaiseurElement(Faiseur& faiseur, size_t elementIndex);
    void addFaiseur(Faiseur& faiseur);    
    
    int getNumRows() const { return nbRows; }
    int getNumCols() const { return nbCols; }
    double getCellSize() const { return cellSize; }
    const GridCell& getCell(int row, int col) const { return cells[row][col]; }

    I2d getCellLocation(double x, double y);
    std::vector<I2d> getNearCells(const I2d& coords) const;
    void clearProcessedFaiseurs(const std::set<I2d>& cellLocations);
};      


enum Status
{
    ONGOING,
    WON,
    LOST
};

class Jeu{
private:
    Cercle arena;
    std::vector<Particule> particules;
    std::vector<Faiseur> faiseurs;
    Chaine chaine;
    Grid grid;
    unsigned int score;
    Mode mode;
    Status gameStatus;
    S2d butIntermediaireGuidage;
    bool butIntDef = false;
    S2d posBut;
    bool butDef = false;
    
public:
    Jeu();
    ~Jeu() {clear();}
    const Cercle& getArena() const{return arena;}
    const std::vector<Particule>& getParts() const{return particules;}
    const std::vector<Faiseur>& getFas() const{return faiseurs;}
    Chaine& getChaine() {return chaine;}
    unsigned int getScore() const{return score;}
    Mode getMode() const{return mode;}
    const S2d& getButGuidage() const {return posBut;}
    
    void addParticule(const Particule& particule){particules.push_back(particule);}
    void addFaiseur(const Faiseur& faiseur){faiseurs.push_back(faiseur);}
    void updateChaine(const S2d& pos);
    void setScore(unsigned int newScore){score = newScore;}
    void setMode( const Mode& newMode);
    void setButGuidage(const S2d& but);
    void setButIntGuidage(const S2d& but);
    void algoGuidage();
    void updateGrid();
    bool verifyGrid();
    bool interFaiseurCollisons(std::vector<FaiseurElement> faiseurList);

    bool chaineFaiseurCollisons(std::vector<ChaineElement> chaineList,
                                std::vector<FaiseurElement> faiseurList,
                                bool message = true);

    bool saveToFile(const std::string& filename) const;
    bool test(const std::string& filename);
    void clear();
    Status getStatus() const { return gameStatus; }
    void setStatus(Status status) { gameStatus = status; }
    bool updateParticules();
    bool updateFaiseurs();
    bool checkFaiseurHeadCollision(Faiseur& faiseur);
    std::set<I2d> findCellLocations(const Faiseur& faiseur);
    bool checkFaiseurChaineCollision(Faiseur& faiseur);
    std::vector<ChaineElement> getChaineElements();
    std::vector<FaiseurElement>getFaiseurElements();
    void removePart(size_t index);
    void clearChaine();
    void draw();
    bool checkWin();
    void guidageLogic();
};



#endif