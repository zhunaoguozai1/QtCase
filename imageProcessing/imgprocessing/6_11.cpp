#include<iostream>
using namespace std;

#include<opencv2/imgcodecs.hpp>
#include<opencv2/highgui.hpp>
#include<opencv2/imgproc.hpp>
using namespace cv;

int main()
{
    Mat bgrImg = imread("E:/MyCode/Qtcode/Case/Event/lena.jpg");
    Mat grayImg,binaryImg1,binaryImg2;

    cvtColor(bgrImg,grayImg,COLOR_BGR2GRAY);
    imshow("Gray Image",grayImg);

    threshold(grayImg,binaryImg1,150,255,THRESH_BINARY);
    imshow("Binary Image(BINARY)",binaryImg1);

    threshold(grayImg,binaryImg2,0,255,THRESH_OTSU);
    imshow("Binary Image(OTSU)",binaryImg2);

    waitKey(0);
    return 0;


}
