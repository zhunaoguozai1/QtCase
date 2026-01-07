#ifndef COMPLEX_H
#define COMPLEX_H
#include<iostream>
class Complex
{
    double real,img;
public:
    Complex(double _real=0,double _img=0);
    double getReal() const;
    double getImg() const;
    void setReal(double _real);
    void setImg(double _img);
    void show() const;
    Complex add(const Complex&b);
};

Complex add(const Complex&a,const Complex&b);

#endif // COMPLEX_H
