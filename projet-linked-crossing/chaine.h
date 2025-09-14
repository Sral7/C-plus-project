// chaine.h   Lars Clausen , Luca Gubelmann V2
#ifndef CHAINE_H
#define CHAINE_H
#include <iostream>
#include <vector>
#include "tools.h"
#include "constantes.h"
#include "message.h"

class Chaine{
private:
    std::vector<S2d> articulations;
    std::vector<double> segLongs;
    bool valid = true;
public:
    Chaine() {}
    std::vector<S2d>& getArticulations() {return articulations;}
    const std::vector<S2d>& getArticulations() const { return articulations; }
    void setLastArticulation(S2d last);
    bool checkValid() const {return valid;}
    void addArticulation(const S2d& position);
    void clear();
    void draw();

    void calculSegLongs();
    double getSegLongs(size_t firstArtIndex) const;
};

#endif