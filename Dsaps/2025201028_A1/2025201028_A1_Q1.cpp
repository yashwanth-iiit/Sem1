#include <opencv2/opencv.hpp>

#include <iostream>
#include <string>
#include <climits>

using namespace cv;
using namespace std;

int* seamCarving(Mat red, Mat green, Mat blue){
    int sx = red.rows;
    int sy = red.cols;

    int** energy = new int*[sx];
    for(int i = 0; i < sx; i++) {
        energy[i] = new int[sy];
    }
    for(int i=0;i<sx;i++){
        for(int j=0;j<sy; j++){
            if(i == 0 || i == sx-1 || j == 0 || j == sy-1)
                energy[i][j] = INT_MAX;
            else
            energy[i][j] =  abs(red.at<uchar>(i, j - 1) - red.at<uchar>(i, j + 1)) +
                            abs(red.at<uchar>(i - 1, j) - red.at<uchar>(i + 1, j)) +
                            abs(green.at<uchar>(i, j - 1) - green.at<uchar>(i, j + 1)) +
                            abs(green.at<uchar>(i - 1, j) - green.at<uchar>(i + 1, j)) +
                            abs(blue.at<uchar>(i, j - 1) - blue.at<uchar>(i, j + 1)) +
                            abs(blue.at<uchar>(i - 1, j) - blue.at<uchar>(i + 1, j));
        }
    }

    int** parent = new int*[sx];
    long long** dp = new long long*[sx];
    for (int i = 0; i < sx; i++){
        dp[i] = new long long[sy];
        parent[i] = new int[sy];
    }

    for(int i=0;i<sy;i++)
        dp[0][i] = energy[0][i];

    for(int i=1;i<sx;i++){
        for(int j=0;j<sy;j++){
            long long left = (j>0) ? dp[i-1][j-1] : LLONG_MAX;
            long long mid = dp[i-1][j];
            long long right = (j<sy-1) ? dp[i-1][j+1] : LLONG_MAX;

            dp[i][j] = energy[i][j] + min(left,min(mid,right));
            if(left <= mid && left <= right) parent[i][j] = j-1;
            else if(mid <= left && mid <= right) parent[i][j] = j;
            else parent[i][j] = j+1;
        }
    }

    int* seam = new int[sx];

    int index = 0;
    for(int i=0;i<sy;i++)
        if(dp[sx-1][i] < dp[sx-1][index]) 
            index = i;
    
    seam[sx-1] = index;

    int i = sx-1;
    while(i>0){
        seam[i-1] = parent[i][index];
        index = parent[i][index];
        i--;
    }
    
    for (int i = 0; i < sx; i++) {
        delete[] energy[i];
        delete[] dp[i];
        delete[] parent[i];
    }
    delete[] energy;
    delete[] dp;
    delete[] parent;

    return seam;
}

void strip(Mat &image, int* seam){
    int sx = image.rows;
    int sy = image.cols;

    for(int i=0; i<sx; i++){
        for(int j=seam[i]; j<sy-1; j++){
            image.at<Vec3b>(i,j) = image.at<Vec3b>(i,j+1);
        }
    }
    image = image(Rect(0,0,sy-1,sx)).clone();
}


int main(int argc, char** argv){
    cout << "Inputfile :";
    string s;
    getline(cin, s);
    cv::Mat image = imread(s);
    if(image.empty()){
        cout<<"No image :("<<endl;
        return -1;
    }



    String WindowName = "Original Image";
    namedWindow(WindowName);
    imshow(WindowName, image);
    
    cout<<"Original width : "<<image.cols<<endl; 
    cout<<"Original height : "<<image.rows<<endl; 
    cout<<"Enter width required in pixels : "; 
    int n; cin>>n;
    if(n>image.cols){
        cout<<"Error : entered more width than image\n";
        return 1;
    }
    if(n <= 0){
        cout<<"Error : can't generate zero point image\n";
        return 1;
    }
    n = image.cols - n;

    cout << "Enter height required in pixels : "; 
    int m; cin>>m;
    if(m>image.rows){
        cout<<"Error : entered more height than image\n";
        return 1;
    }
    if(m <= 0){
        cout<<"Error : can't generate zero point image\n";
        return 1;
    }
    m = image.rows - m;

    

    String resized = "new image";
    namedWindow(resized, WINDOW_AUTOSIZE);

    for(int i=0;i<n;i++){
        Mat channels[3];
        split(image,channels);
        int* removeseam = seamCarving(channels[2], channels[1], channels[0]);
        strip(image, removeseam);
        delete[] removeseam;
        imshow(resized, image);
        waitKey(1);
    }

    
    
    for(int i=0;i<m;i++){
        rotate(image, image, ROTATE_90_CLOCKWISE);
        Mat channels[3];
        cv::split(image,channels);
        int* removeseam = seamCarving(channels[2], channels[1], channels[0]);
        strip(image, removeseam);
        delete[] removeseam;
        rotate(image, image, ROTATE_90_COUNTERCLOCKWISE);
        imshow(resized, image);
        waitKey(1);
    }

    // Extract filename and extension
    size_t lastdot = s.find_last_of(".");
    string rawname = s.substr(0, lastdot);
    string extension = s.substr(lastdot);

    string output_s = rawname + "_carved" + extension;
    imwrite(output_s, image);

    waitKey(0);
    destroyAllWindows();    
    return 0;

}