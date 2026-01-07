#include "complex.h"


Complex::Complex(double _real, double _img)
    :real(_real)
    ,img(_img){}

double Complex::getReal() const
{
    return real;
}

double Complex::getImg() const
{
    return img;
}

void Complex::setReal(double _real)
{
    real=_real;
}

void Complex::setImg(double _img)
{
    img=_img;
}

void Complex::show() const
{
    std::cout<<"("<<real<<"+"<<img<<"i)";
}

Complex Complex::add(const Complex &b)
{
    Complex result;
    result.setReal(real+b.real);
    result.setImg(img+b.img);
    return result;
}



Complex add(const Complex &a, const Complex &b)
{
    Complex result;
    result.setImg(a.getImg()+b.getImg());
    result.setReal(a.getReal()+b.getReal());
    return result;
}
