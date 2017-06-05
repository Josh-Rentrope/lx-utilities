#include "CPPPiece.h"
#include "UDPDefs.h"
#include <opencv2/core/core.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <thread>

#include <boost/array.hpp>
#include <boost/asio.hpp>
#include <boost/bind.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/thread.hpp>

using namespace cv;
CPPPiece::CPPPiece(UDPClient* clie, UDPServer* serv)
{
    this->client = clie;
    this->server = serv;
}

CPPPiece::~CPPPiece()
{
    //dtor
}

void CPPPiece::sendImage(cv::Mat Image){
        ///This gets the size of the image and puts it into a string data member for sending

        cv::Size sz = Image.size();
        int total = sz.width * sz.height * Image.channels();
        std::vector<uchar> data(Image.ptr(), Image.ptr() + total);
        std::string matAsString (data.begin(),data.end());
        //img.data.length();
        ///Debug
        //std::cout << matAsString.length() << std::endl;
        //std::string matAsString = "Lets Do something bold and adventurous tonight";


        ///Set the Control Parameters Width, Height and Image Type
        char control[80];
        memset(control, 0, 80);
        sprintf(control, "ControlWidth%04d", sz.width);
        client->send(control);
        client->send(control);
        memset(control, 0, 80);
        sprintf(control, "ControlHeight%04d",sz.height);
        client->send(control);
        memset(control, 0, 80);
        sprintf(control, "ControlType%02d", Image.type());
        client->send(control);
        ///Tells the Server that that incoming messages are for image data
        client->send("New Frame");

        //std::cout <<"Indices: " << sz.width*3 << std::endl;
        ///Visual
        namedWindow( "Preview", CV_WINDOW_AUTOSIZE );
        ///Sends the image row by row and waits for 1 ms before sending the new request
        ///This is where the optimization would happen, sending  max buffer size, and then letting the server deal with the additional space
        for(int i= 0; i<=matAsString.length(); i+= 65507){
            if(matAsString.length()-65507 > i){
                client->send(matAsString.substr(i,65507));
            }
            else{
                client->send(matAsString.substr(i,matAsString.length()%65507));
            }
            cv::waitKey(1);
        }/**/

        imshow("Preview", Image);/**/


        //client.send(matAsString);

        waitKey(1);
        client->send("Stop Frame");
        client->send("Stop Frame");///Sometimes, control commands need to be sent twice, I sent the first control command and the Stop Frame twice


}

int notMain()
{

    //std::cout << server;
    cv::Mat frame;

    //data/smallFace.png
    Mat img = imread("./data/Wayward_Cover.PNG", CV_LOAD_IMAGE_COLOR);
    if(img.empty()){

        img = imread("../../data/Wayward_Cover.PNG", CV_LOAD_IMAGE_COLOR);

        if(img.empty()){
            return -1;
        }
    }
    ;
    boost::asio::io_service io_service;

//capture.open("data/transVid.mp4");

    //std::cout << "Hello? " << img.rows<< ":" << img.cols << ":" << img.type()<<std:: endl;
    //std::cout << img.rows<< ":" << img.cols << ":" << img.type();
    UDPClient client(io_service, "localhost", "1338");///Sending to 1338, Receiving on 1337



    /* ///This is for the Client Side Reconstruction
    std::vector<uchar> vectordata(matAsString.begin(),matAsString.end());
    cv::Mat data_mat(26, 26, 16, vectordata.data());
    cv::imshow("Reconstruction Veri", data_mat);/**/
    imshow("Preview", img);
    //waitKey(0);

    //client.send("Done");


    ///Displayer object will handle displaying the mats
    Visualizer::Displayer display;


    UDPServer server(io_service, display);

    //std::thread displayT(&Displayer::display, &display);
    //std::cout << "Display init" << std::endl;
    //std::thread serviceT(&boost::asio::io_service::run, &io_service);

    ///IO Service needs to be thread so that original handle can update the cv Window
    boost::thread bt(boost::bind(&boost::asio::io_service::run, &io_service));
    //io_service.run();/**/
    //std::cout << "IO service" << std::endl;
    CPPPiece cpp(&client,&server);
    cpp.sendImage(img);

    //display.display();

    waitKey(0);
    return 0;
}

