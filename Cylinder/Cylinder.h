#pragma once
#include<iostream>

#ifndef PI
const double PI = 3.1415926;
#endif
class Cylinder
{
public:
	Cylinder(int r,int h);
	double calculateVolume();
	double calculateSurfaceArea();
private:
	int mHeight;
	int mRadius;
};