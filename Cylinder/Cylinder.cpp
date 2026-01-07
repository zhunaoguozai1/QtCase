#include"Cylinder.h"
#include<cmath>

Cylinder::Cylinder(int r, int h) {
	mRadius = r;
	mHeight = h;
}
double Cylinder::calculateSurfaceArea() {
	return 2 *( PI * mRadius * mHeight + PI * mRadius * mRadius);
}
double Cylinder::calculateVolume() {
	return PI * mRadius * mRadius * mHeight;
}