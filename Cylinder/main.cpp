#include"Cylinder.h"
   
int main() {
	int r, h;
	std::cout << "请输入圆柱体的底面半径和高:";
	std::cin >> r >> h;
	Cylinder c(r, h);
	std::cout << "圆柱体的表面积为："<<c.calculateSurfaceArea()<<std::endl;
	std::cout << "圆柱体的体积为：" << c.calculateVolume() << std::endl;
	return 0;
}