// chaine.cc  Lars Clausen, Luca Gubelmann 50%/50%
#include "chaine.h"
using namespace std;


void Chaine::addArticulation(const S2d& position){
    
    Vecteur posVector(S2d(0,0), position);
    if (posVector.calculNorme() > r_max){
        cerr<< message::articulation_outside(position.x,position.y);
        valid = false;
    }

    if(articulations.empty()){
        if ( posVector.calculNorme() < r_max - r_capture){
            cerr << message::chaine_racine(position.x,position.y);
            valid = false;
        }
    }else{
        Vecteur newArticulation(articulations.back(), position);
        if (newArticulation.calculNorme() > r_capture){
            cerr<<message::chaine_max_distance(articulations.size() - 1);
            valid = false;
        }

    }
    
    articulations.push_back(position);
}   

void Chaine::clear(){
    articulations.clear();
    segLongs.clear();
    valid = true;
}

void Chaine::draw(){
    for (size_t i = 0; i < articulations.size(); ++i) {
        tools_draw_circle(articulations[i], r_viz, RED, true, RED);
        
        if (i + 1 < articulations.size()) {  //On dessine pour toutes sauf le dernier 
            tools_draw_line(articulations[i], articulations[i+1], RED);
        }

        if(i + 1 == articulations.size()){
            tools_draw_circle(articulations[i], r_capture, RED, false, GREY);
        }
    }
}

void Chaine::setLastArticulation(S2d last){
    if(!articulations.empty()){
        articulations.back() = last;
    }
}

void Chaine::calculSegLongs() {
    segLongs.clear();
    if (articulations.size() < 2) {
        return;                // Pas assez d'articulations pour former des segments
    }
    for (size_t i = 0; i < articulations.size() - 1; ++i) {
        Vecteur segment(articulations[i], articulations[i+1]);
        segLongs.push_back(segment.calculNorme());
    }
}

double Chaine::getSegLongs(size_t firstArtIndex) const {
   
    if (firstArtIndex < segLongs.size()) {
        return segLongs[firstArtIndex];
    }
   
    if (!segLongs.empty()) return segLongs.back(); 
    
    return r_capture; 
}