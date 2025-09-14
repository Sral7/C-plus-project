//  mobile.h   Lars Clausen, Luca Gubelmann V2 90% Lars / 10% Luca
#include "mobile.h"
using namespace std;

bool intervalCheck(double num, double upper, double lower){
    if ( num < lower || num > upper) return false;
    return true;
}
bool angleCheck(double angle){
    if(intervalCheck(angle, M_PI,-M_PI)) return true;
    return false;
}
bool disCheck(double displacemnt){
    if(intervalCheck(displacemnt, d_max)) return true;
    cerr<<message::mobile_displacement(displacemnt);
    return false;
}
bool countCheck(unsigned int count){
    if(intervalCheck(count,time_to_split)) return true;
    cerr<<message::particule_counter(count);
    return false;
}
bool radiusCheck(double radius){
    if(intervalCheck(radius,r_max_faiseur,r_min_faiseur)) return true;
    cerr<<message::faiseur_radius(radius);
    return false;
}
bool nbeCheck(unsigned int nb_elements){
    if (nb_elements > 0) return true;
    cerr<<message::faiseur_nbe(nb_elements);
    return false;
}

Mobile::Mobile( const S2d& pos, double a, double d):
    position(pos), angle(a), displacement(d)
{}

void Mobile::setAngle( double newAngle){
    if (angleCheck(newAngle)){
        angle = newAngle;
    }
}
void Mobile::setDis(double newDis){
    if (disCheck(newDis)){
        displacement = newDis;
    }
}
Particule::Particule(S2d pos,double a,double d,unsigned c):
    Mobile(pos,a,d),count(c){
        validatePartData(d,c);
    }

void Particule::validatePartData(double d, unsigned c){
    if(disCheck(d) && countCheck(c)){ valid = true;}
    
}
void Particule::setTime(unsigned newCount){
    if (countCheck(newCount)){count = newCount;}
}

void Particule::updateParticulePos(const Cercle& arena){
    Vecteur movement(position, displacement, angle);
    S2d nextPos = movement.getStop();
    
    if(arena.PdansC(nextPos, true)) {
        position = nextPos;
    } else {

        movement.getRebound(arena.getOrigin(), displacement);
        position = movement.getStop();
        angle = movement.getAngle();
    }
}
void Particule::draw(){
    tools_draw_circle(getPos(), r_viz, GREEN, true, CYAN);
}

Faiseur::Faiseur(S2d pos,double a,double d,double r,unsigned nbe, size_t idx):
    Mobile(pos,a,d),radius(r),nb_elements(nbe), index(idx){
        validateFasData(d,radius,nbe);
        plannedMove.headRadius = radius;
    }

void Faiseur::validateFasData(double d,double radius, unsigned nbe){
    if(disCheck(d) && radiusCheck(radius) && nbeCheck(nbe)){ valid = true;}
}   
void Faiseur::setRadius(double newRadius){
    if (radiusCheck(radius)){radius = newRadius;}
}
void Faiseur::setNbe(unsigned newNbe){
    if (nbeCheck(newNbe)) {nb_elements = newNbe;}
}

void Faiseur::generateElements(const Cercle& arena){
    elements.clear();
    double placementAngle = angle +M_PI; 
    S2d currentPos = position;
    elements.push_back(Cercle(currentPos,radius));

    for (unsigned i(1); i<nb_elements; i++){
        
        Vecteur nextElement(currentPos,displacement,placementAngle );
        nextElement.normaliserAngle();
        S2d nextPos = nextElement.getStop();
        Cercle element(nextPos,radius);

        if (!arena.CdansCC(element,true)){

            nextElement.getRebound(arena.getOrigin(),displacement);
            placementAngle = nextElement.getAngle();
            currentPos = nextElement.getStop();
            
        }else{
            currentPos = nextPos;
        }
        elements.push_back(Cercle(currentPos,radius));
    }
}


void Faiseur::updatePlannedMove(const Cercle& arena) {
    
    Vecteur construction = Vecteur(position, displacement, angle);
    S2d nextPos = construction.getStop();
    
    if (arena.CdansCC(Cercle(nextPos, radius),true)) {
        plannedMove.nextPos = nextPos;
    } else {
        plannedMove.needsReflection = true;
        
        construction.getRebound(arena.getOrigin(), displacement);

        plannedMove.reflexedAngle = construction.getAngle();
        plannedMove.nextPos = construction.getStop();
    }
}
void Faiseur::executeMove(const Cercle& arena){
    elements.clear();
    position = plannedMove.nextPos;
    if(plannedMove.needsReflection){
        angle = plannedMove.reflexedAngle;
    }
    plannedMove.isProcessed = true;
    plannedMove.needsReflection = false;
    generateElements(arena);
}

void Faiseur::draw() {
    for(auto cercle : elements){
        tools_draw_circle(cercle.getOrigin(), radius, BLUE, false, GREY);
    }
}
