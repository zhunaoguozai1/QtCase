#include "line.h"
#include<iostream>

Line::Line() {}

Line::Line(QPoint _begin, QPoint _end, QColor _color, int _penWidth)
    :begin(_begin),end(_end),color(_color),penWidth(_penWidth)
{

}

QPoint Line::getBegin()
{
    return begin;
}

QPoint Line::getEnd()
{
    return end;
}

QColor Line::getLineColor()
{
    return color;
}

int Line::getPenWidth()
{
    return penWidth;
}

QTextStream &operator<<(QTextStream&stream,const Line&line){
            stream<<Qt::endl<<line.begin.x()<<" "<<line.begin.y()<<" "
           <<line.end.x()<<" "<<line.end.y()<<" "<<line.color.red()<<" "<<line.color.green()<<" "<<line.color.blue()<<" "
           <<line.color.alpha()<<" "<<line.penWidth;
    return stream;

}
QTextStream &operator>>(QTextStream&stream,Line&line){
    int tmp;
    stream>>tmp;
    line.begin.setX(tmp);
    stream>>tmp;
    line.begin.setY(tmp);
    stream>>tmp;
    line.end.setX(tmp);
    stream>>tmp;
    line.end.setY(tmp);
    stream>>tmp;
    line.color.setRed(tmp);
    stream>>tmp;
    line.color.setGreen(tmp);
    stream>>tmp;
    line.color.setBlue(tmp);
    stream>>tmp;
    line.color.setAlpha(tmp);
    stream>>line.penWidth;
    return stream;
}
