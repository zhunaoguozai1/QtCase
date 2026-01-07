#include "complex.h"
#include<iostream>

Complex::Complex(double _real, double _img):real(_real),img(_img){}

Complex Complex::operator+(const Complex &b)
{
    Complex result;
    result.real=this->real+b.real;
    result.img=this->img+b.img;
    return result;
}

Complex Complex::operator++()
{
    this->real =this->real+1;
    return *this;
}
Complex operator-(const Complex&a,const Complex&b)
{
    Complex result;
    result.real=a.real-b.real;
    result.img=a.img-b.img;
    return result;
}
// 后缀运算是先使用a，再自减
Complex operator--(Complex&a,int){
    Complex result=a;
    a.real=a.real-1;
    return result;
}
std::ostream& operator<<(std::ostream& out,const Complex&a){
    out<<"("<<a.real<<"+"<<a.img<<"i)";
    return out;
}
std::istream& operator>>(std::istream& in,Complex&a){
    in>>a.real>>a.img;
    return in;
}

