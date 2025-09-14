// graphic.h Lars Clausen,Luca Gubelmann V1
#ifndef GRAPHIC_H
#define GRAPHIC_H

enum Color
{
    WHITE,
    GREY,
    BLACK,
    RED,
    GREEN,
    BLUE,
    ORANGE,
    PURPLE,
    CYAN
};

void graphic_draw_shape(const int width, const int height, int xc, int yc);

void graphic_draw_circle(double centerX, double centerY, double radius, Color color,
                         bool fill, Color fillcolor);
                         
void graphic_draw_line(double startX,double startY, 
                       double endX,double endY, Color color);

#endif 