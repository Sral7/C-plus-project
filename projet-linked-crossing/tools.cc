//  tools.cc Luca Gubelmann,Lars Clausen V2 100% Luca

#include <iostream>
#include <cmath>
#include <stdexcept>
#include "tools.h"

using namespace std;

void tools_draw_circle(const S2d& center, double radius, Color color,
    bool fill, Color fillcolor)
{
    graphic_draw_circle(center.x,center.y, radius, color, fill, fillcolor); 
}

void tools_draw_line(const S2d& start, const S2d& end, Color color) {
    graphic_draw_line(start.x,start.y, end.x,end.y, color);
}

bool I2d::operator<(const I2d& other) const{
    if (i == other.i) {
        return j < other.j;
    }
    return i < other.i;
}

S2d operator+(S2d const& p, Vecteur const& v){
    return {p.x + v.getDx(), p.y + v.getDy()};
}

// Vecteur
Vecteur::Vecteur(const S2d& staart, const double& norm, const double& aangle)
    : start(staart), norme(norm), angle(aangle) { updateCartesien(); }

Vecteur::Vecteur(const S2d& p1, const S2d& p2)
    : start(p1), stop(p2) { updatePolaire(); }

void Vecteur::setPolaire(double nor, double ang) {
    norme = nor;
    angle = ang;
    updateCartesien();
}
void Vecteur::setCartesien(const double& stat, const double& stopp) {
    dy = stat;
    dx = stopp;
    updatePolaire();
}
Polaire Vecteur::inPolar() {
    return {calculNorme(), calculAngle()};
}
Vecteur Vecteur::inCartesian(const Polaire& p) {
    S2d start(0, 0);
    S2d stop(cos(p.theta) * p.r, sin(p.theta) * p.r);
    return Vecteur(start, stop);
}

Vecteur Vecteur::operator+(Vecteur& recu) const{
    S2d res = {start.x + recu.dx, start.y + recu.dy};
    return Vecteur(start, res);
}
Vecteur Vecteur::operator-(Vecteur& recu) const{
    S2d res = {start.x - recu.dx, start.y - recu.dy};
    return Vecteur(start, res);
}
Vecteur Vecteur::operator*(const double& alpha) const{     //par un scalaire
    return Vecteur(start, norme * alpha, angle);
}
double Vecteur::operator*(const Vecteur& recu) const{    //par un autre vecteur
    return (dx * recu.dx + dy * recu.dy);
}
Vecteur Vecteur::unitaire() const{
    if (norme < epsil_zero) {       // div /0
        return Vecteur(start, 0.0, 0.0); 
    }
    return Vecteur(start, 1, angle); 
}

void Vecteur::normaliserAngle() {
    while (angle <= -M_PI) angle += 2 * M_PI;
    while (angle > M_PI) angle -= 2 * M_PI;
}
void Vecteur::reflechi(const S2d& origin) {
    Vecteur v_beta(origin, start);
    double beta = v_beta.calculAngle();
    double new_angle = 2 * beta - angle + M_PI;

    angle = new_angle;
}
void Vecteur::getRebound(const S2d& origin, double distance){
    reflechi(origin);
    normaliserAngle();
    setPolaire(distance, angle);

}

void Vecteur::updatePolaire() {
    dx = stop.x - start.x;
    dy = stop.y - start.y;
    norme = sqrt((dx * dx) + (dy * dy));
    angle = atan2(dy, dx);
}
void Vecteur::updateCartesien() {
    dx = norme * cos(angle);
    dy = norme * sin(angle);
    stop.x = dx + start.x;
    stop.y = dy + start.y;
}

// Cercle
bool Cercle::PdansC(S2d& point, const bool& epsil_ok) const {
    Vecteur vect_OP(origin, point);
    double new_radius = radius;
    if(epsil_ok) {
        new_radius = radius - epsil_zero;
    }
    return vect_OP.calculNorme() < new_radius;
}
bool Cercle::CdansCC(const Cercle& cc, const bool& epsil_ok) const {
    Vecteur vect_CC(origin, cc.origin);
    double new_radius = radius;
    if(epsil_ok) {
        new_radius = radius - epsil_zero;
    }
    return (vect_CC.calculNorme() + cc.radius) <= new_radius;
}
bool Cercle::intersecteC(const Cercle& cc, const bool& epsil_ok) const {
    Vecteur vect_CC(origin, cc.origin);
    double new_radius = radius;
    if(epsil_ok) {
        new_radius = radius + epsil_zero;
    }
    return vect_CC.calculNorme() < (cc.radius + new_radius);
}

S2d findArenaIntersection(const Vecteur& v, const Cercle& arena) {
   
    S2d O = v.getStart();
    S2d vel      = { v.getDx(), v.getDy() };
    double radius = arena.getRadius();

    double a = vel.x * vel.x + vel.y * vel.y;
    double b = 2 * (O.x * vel.x + O.y * vel.y);
    double c = O.x * O.x + O.y * O.y - radius * radius;
    double delta = b * b - 4 * a * c;
    if (delta <= 0) return O;

    double t1 = (-b + sqrt(delta)) / (2 * a);
    double t2 = (-b - sqrt(delta)) / (2 * a);

    bool valid1 = (t1 > 0.0);
    bool valid2 = (t2 > 0.0);

    double t;
    if (valid1 && valid2) {
        t = min(t1, t2);
    } else if (valid1) {
        t = t1;
    } else if (valid2) {
        t = t2;
    } else {
        return O;
    }

    S2d collision_point = {
        O.x + t * vel.x,
        O.y + t * vel.y
    };
    return collision_point;
}
