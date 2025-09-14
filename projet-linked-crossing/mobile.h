//  mobile.h   Lars Clausen,Luca Gubelmann V2
#ifndef MOBILE_H
#define MOBILE_H

#include <iostream>
#include <cmath>
#include <vector>
#include "tools.h"
#include "constantes.h"
#include "message.h"


bool intervalCheck(double num, double upper, double lower=0);
bool angleCheck(double angle);
bool disCheck(double d);
bool countCheck(unsigned int count);
bool radiusCheck(double r);
bool nbeCheck(unsigned int nbe);


class Mobile {
protected:
    S2d position;
    double angle;
    double displacement;
    bool valid = false;
public:
    Mobile( const S2d& pos, double a, double d); 
    virtual ~Mobile() = default;
    S2d getPos() const{return position;}
    double getAngle() const{return angle;}
    double getDis() const{return displacement;}
    bool checkValid() const { return valid;}

    void setPos(const S2d& newPos){position = newPos;};
    void setAngle( double newAngle);
    void setDis(double newDis);

    virtual void draw() = 0;
};

class Particule : public Mobile{
private:
    unsigned count;
    void validatePartData(double d, unsigned c);
public:
    Particule(S2d pos={0,0},double a=0.,double d=0.,unsigned c=0);
    ~Particule() = default;
    unsigned getTime() const{return count;}
    bool timeToSplit() const{return count == time_to_split;}
    void setTime(unsigned newCount);
    void updateParticulePos(const Cercle& arena);
    void draw()override;
};


struct HeadMovement {
    S2d nextPos;
    double headRadius;
    bool needsReflection;
    double reflexedAngle;
    bool isProcessed;
    
    HeadMovement() : needsReflection(false), isProcessed(false) {}
};

class Faiseur : public Mobile{
private:
    double radius;
    unsigned nb_elements;
    std::vector<Cercle> elements;
    size_t index;
    HeadMovement plannedMove;
    void validateFasData(double d,double radius, unsigned nbe);


public:
    Faiseur(S2d pos,double a,double d,double r,unsigned nbe, size_t idx);
    ~Faiseur() = default;
    
    double getRadius() const{return radius;}
    unsigned getNbe() const{return nb_elements;}
    const std::vector<Cercle>& getElements() const{return elements;}
    size_t getIndex() const{return index;}
    
    void setRadius(double newRadius);
    void setNbe(unsigned newNbe);
    void setIndex(size_t newIndex){index = newIndex;}
    
    void generateElements(const Cercle& arena);
    HeadMovement& getPlannedMove() { return plannedMove; }
    void updatePlannedMove(const Cercle& arena);
    void executeMove(const Cercle& arena);

    void draw()override;
};

#endif