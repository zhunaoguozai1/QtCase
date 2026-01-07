#ifndef LINE_H
#define LINE_H

#include<QPoint>
#include<QColor>
#include<QTextStream>

class Line
{
    QPoint begin,end;
    QColor color;
    int penWidth;
public:
    Line();
    Line(QPoint _begin,QPoint _end,QColor _color,int _penWidth);
    QPoint getBegin();
    QPoint getEnd();
    QColor getLineColor();
    int getPenWidth();
    friend QTextStream &operator<<(QTextStream&stream,const Line&line);
    friend QTextStream &operator>>(QTextStream&stream,Line&line);
};

#endif // LINE_H
