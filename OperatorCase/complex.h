#ifndef COMPLEX_H
#define COMPLEX_H
#include<iostream>
class Complex
{
    double real,img;
public:
    Complex(double _real=0,double _img=0);
    // void show() const;
    Complex operator+(const Complex&b);
    Complex operator++();      // 前缀
    friend Complex operator-(const Complex&a,const Complex&b);
    friend Complex operator--(Complex&a,int);   // 后缀
    friend std::ostream& operator<<(std::ostream& out,const Complex&a);
    friend std::istream& operator>>(std::istream& in,Complex&a);
};

#endif // COMPLEX_H
