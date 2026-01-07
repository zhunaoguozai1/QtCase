// #include<iostream>
// using namespace std;

// #include<opencv2/imgcodecs.hpp>
// #include<opencv2/highgui.hpp>
// using namespace cv;

// int main(){
//     Mat img = imread("E:/MyCode/Qtcode/Case/Event/lena.jpg");
//     if(!img.data){
//         cout<<"Can't read Data from file.";
//     }else{
//         imshow("Image",img);
//     }
//     imwrite("../6_10/lena.jpg",img);

//     Mat imgGray = imread("E:/MyCode/Qtcode/Case/Event/lena.jpg",IMREAD_GRAYSCALE);
//     if(!imgGray.data){
//         cout<<"Can't read Data from file.";
//     }else {
//         namedWindow("Gray Image",WINDOW_NORMAL);
//         imshow("Gray Image",imgGray);
//     }

//     for( int row =0;row<img.rows;row++){
//         for(int col =0;col<img.cols;col++){
//             if(img.channels()==3){
//                 img.at<Vec3b>(row,col)[0] = 255-img.at<Vec3b>(row,col)[0];
//                 img.at<Vec3b>(row,col)[1] = 255-img.at<Vec3b>(row,col)[1];
//                 img.at<Vec3b>(row,col)[2] = 255-img.at<Vec3b>(row,col)[2];
//             }
//         }
//     }
//     imshow("Image Inversion",img);

//     for(int row=0;row<imgGray.rows;row++){
//         for(int col =0;col<imgGray.cols;col++){
//             if(imgGray.channels()==1){
//                 imgGray.at<uchar>(row,col) = 255 - imgGray.at<uchar>(row,col);
//             }
//         }
//     }
//     imshow("Gray Image Inversion",imgGray);

//     waitKey(0);
//     return 0;

// }
