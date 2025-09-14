// graphic.cc Lars Clausen,Luca Gubelmann 100% Luca

#include "graphic_gui.h"

static const Cairo::RefPtr<Cairo::Context>* ptcr(nullptr);
static void set_color(Color color);
void graphic_set_context(const Cairo::RefPtr<Cairo::Context>& cr) {
    ptcr = & cr;
}

static void set_color(Color color)
{
    double r(0.), g(0.), b(0.);
    switch (color)
    {
    case WHITE:
        r = g = b = 1;
        break;
    case GREY:
        r = g = b = 0.5;
        break;
    case BLACK:
        r = g = b = 0.;
        break;
    case RED:
        r = 1;
        break;
    case GREEN:
        g = 0.65;
        break;
    case BLUE:
        r = g = 0.65;
        b = 1;
        break;
    case ORANGE:
        r = 1;
        g = 0.65;
        break;
    case PURPLE:
        r = b = 0.65;
        break;
    case CYAN:
        g = b = 1;
        break;
    }
    (*ptcr)->set_source_rgb(r, g, b);
}

void graphic_draw_circle(double centerX, double centerY, double radius, Color color,
                         bool fill, Color fillcolor)
{
    if(!ptcr) return;

    (*ptcr)->set_line_width(0.8);
    (*ptcr)->arc(centerX, centerY, radius, 0.0, 2.0*M_PI);  // angle1, angle2

    if(fill){
        set_color(fillcolor);
        (*ptcr)->fill_preserve();  
    }
    set_color(color);
    (*ptcr)->stroke();
}

void graphic_draw_line(double startX,double startY, 
                       double endX,double endY, Color color)
{
    if(!ptcr) return;
    (*ptcr)->set_line_width(0.8);
    set_color(color);

    (*ptcr)->move_to(startX, startY);
    (*ptcr)->line_to(endX, endY);
    (*ptcr)->stroke();
}

