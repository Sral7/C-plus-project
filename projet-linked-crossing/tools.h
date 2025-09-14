//  tools.h  Luca Gubelmann,Lars Clausen V2
#ifndef TOOLS_H
#define TOOLS_H

#include <cmath>
#include <iostream>
#include "graphic.h"

#define _USE_MATH_DEFINES
constexpr double epsil_zero(0.5);

struct S2d {
    S2d() : x(0.0), y(0.0) {}
    S2d(double xx, double yy) : x(xx), y(yy) {}
    
    double x;
    double y;
};

struct I2d{
    int i,j;
    //to be able to set(I2d) for uniqueness
    bool operator<(const I2d& other) const;
};

struct Polaire {
    Polaire() : r(0.0), theta(0.0) {}
    Polaire(const double& rr, const double thetta) : r(rr), theta(thetta) {}

    double r;
    double theta;
};

class Vecteur {
public:
    Vecteur() : start{0, 0}, stop{0, 0} { updatePolaire(); }
    Vecteur(const S2d& staart, const double& norm, const double& aangle);  //En polaire
    Vecteur(const S2d& p1, const S2d& p2);  // En cartésien

    S2d getStart() const { return start; }
    S2d getStop() const { return stop; }
    double getDx() const { return dx; }
    double getDy() const { return dy; }
    S2d getDisplacment() const { return {dx,dy}; }
    double getNorme() const { return norme; }
    double getAngle() const { return angle; }

    void setStart(const S2d& p) { start = p; updatePolaire(); }
    void setStop(const S2d& p) { stop = p; updatePolaire(); }
    void setPolaire(double nor, double ang);
    void setCartesien(const double& stat, const double& stopp);

    double calculNorme() const { return sqrt(dy * dy + dx * dx); }
    double calculAngle() const { return atan2(dy, dx); }

    Polaire inPolar();
    Vecteur inCartesian(const Polaire& p);

    Vecteur operator+(Vecteur& recu) const;
    Vecteur operator-(Vecteur& recu) const;
    Vecteur operator*(const double& alpha) const;
    double operator*(const Vecteur& recu) const;

    Vecteur unitaire() const;
    void normaliserAngle();
    void reflechi(const S2d& origin);
    void getRebound(const S2d& origin,double distance);

private:
    S2d start;
    S2d stop;
    double dx, dy, norme, angle;

    void updatePolaire();
    void updateCartesien();
};

class Cercle {

public:
    Cercle() : origin{0,0}, radius(0.0) {}
    Cercle(S2d orig, double rad) : origin(orig), radius(rad) {}

    double getRadius() const { return radius; }
    S2d getOrigin() const { return origin; }
    void setOrigin(const S2d& o) { origin = o; }
    void setRadius(const double& r) { radius = r; }

    bool PdansC(S2d& point, const bool& epsil_ok = false) const;
    bool CdansCC(const Cercle& cc, const bool& epsil_ok = false) const;
    bool intersecteC(const Cercle& cc, const bool& epsil_ok = false) const;

private:
    S2d origin;
    double radius;
};

void tools_draw_circle(const S2d& center, double radius, Color color,
                       bool fill, Color fillcolor);  //bool fill) ? 

void tools_draw_line(const S2d& start, const S2d& end, Color color);

S2d findArenaIntersection(const Vecteur& v, const Cercle& arena);

S2d operator+(S2d const& p, Vecteur const& v); 

#endif
