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

using boost::asio::ip::udp;
class Displayer{
    public:
        Displayer(){
            cv::namedWindow("Server Display");

        };
        cv::Mat displayMat;
        void display(){
            std::cout << "Display Started" << std::endl;
            while(true){

                cv::waitKey(1000);
                if(!displayMat.empty()){

                    //std::cout << "Display Triggered" << std::endl;
                    cv::imshow("Server Display",displayMat);
                }
            }
            std::cout << "Display Ended" << std::endl;
        }
};
class UDPClient
{
    public:

        udp::socket socket_;
        UDPClient(
            boost::asio::io_service& io_service,
            const std::string& host,
            const std::string& port
        ) : io_service_(io_service), socket_(io_service, udp::endpoint(udp::v4(), 0)) {
            udp::resolver resolver(io_service_);
            udp::resolver::query query(udp::v4(), host, port);
            udp::resolver::iterator iter = resolver.resolve(query);
            endpoint_ = *iter;
        }

        ~UDPClient()
        {
            socket_.close();
        }

        void send(const std::string& msg) {
            //std::cout << "Size: " << msg.size()<<std::endl;
            socket_.send_to(boost::asio::buffer(msg, msg.size()), endpoint_);
        }

        /*void send(boost::asio::buffer& buff) {
            socket_.send_to(buff, endpoint_);
        }*/


    private:
        boost::asio::io_service& io_service_;
        udp::endpoint endpoint_;
};
static void startWindow(Displayer &currentDisplay){
    cv::namedWindow("Start Window");
    cv::Mat img = cv::imread("./data/Wayward_Cover.PNG", CV_LOAD_IMAGE_COLOR);
            if(img.empty()){

                img = cv::imread("../../data/Wayward_Cover.PNG", CV_LOAD_IMAGE_COLOR);
                if(img.empty()){
                    std::cout <<"No File";
                    return;
                }
            }
    cv::imshow("Start Window",img);

    img.copyTo(currentDisplay.displayMat);
}
class UDPServer
{
    public:
      UDPServer(boost::asio::io_service& io_service, Displayer &display)
        : socket_(io_service, udp::endpoint(udp::v4(), 1337))
      {
        currentDisplay = display;
        start_receive();
        //startWindow(currentDisplay);
      }

    private:
      Displayer currentDisplay;
      void start_receive()
      {

        //std::cout << "Start Receive" << std::endl;
        socket_.async_receive_from(
            boost::asio::buffer(recv_buffer_), remote_endpoint_,
            boost::bind(&UDPServer::handle_receive, this,
              boost::asio::placeholders::error));
      }

      void handle_receive(const boost::system::error_code& error)
      {

        //std::cout << "Handle Receive" << std::endl;
        if (!error || error == boost::asio::error::message_size)
        {
          boost::shared_ptr<std::string> message(
              new std::string("Error"));

          socket_.async_send_to(boost::asio::buffer(*message), remote_endpoint_,
              boost::bind(&UDPServer::handle_send, this, message));

          start_receive();
        }
      }

      void handle_send(boost::shared_ptr<std::string> msg/*message*/)
      {
        std::string dataNew(recv_buffer_.begin(), recv_buffer_.end());



        if(dataNew.substr(0,7) == "Control"){
            //std::cout <<dataNew.substr(7,5) <<width << " " << height << " " << type << std::endl;
            ///Control Params
            if(dataNew.substr(7,5) == "Width"){
                width = std::stoi(dataNew.substr(12,4));
            }else if(dataNew.substr(7,6) == "Height"){
                height = std::stoi(dataNew.substr(13,4));
            }else if(dataNew.substr(7,4) == "Type"){
                type = std::stoi(dataNew.substr(11,2));
            }
        }
        else if(dataNew.substr(0,9) == "New Frame"){
            receiving = true;
            data.clear();
        }
        else if(dataNew.substr(0,10) == "Stop Frame"){
            receiving = false;
            //std::cout << "Size: " << data.size() << std::endl;
            //string matAsString (src.begin<unsigned char>(), src.end<unsigned char>());
            ///Makes a New Mat out of the data (vector of uchars)
            std::vector<uchar> reVec(data.begin(), data.begin()+(height*width*3));
            cv::Mat data_mat(height, width, type, reVec.data());
            imshow("Reconstruction", data_mat);

            /*cv::Mat img = cv::imread("./data/Wayward_Cover.PNG", CV_LOAD_IMAGE_COLOR);
            if(img.empty()){

                img = cv::imread("../../data/Wayward_Cover.PNG", CV_LOAD_IMAGE_COLOR);
                if(img.empty()){
                    std::cout <<"No File";
                    return;
                }

            }

            img.copyTo(reconstruction);
            std::cout <<currentDisplay.displayMat << "Before" << std::endl;
            img.copyTo(currentDisplay.displayMat);
            //std::cout <<currentDisplay.displayMat << "After" << std::endl;
            cv::imshow("Reconstruction Veri", reconstruction);/**/

        }
        else if(receiving == true){
            //data.push_back(dataNew);
            ///Push back new data based on the size of the image width
            data.insert(std::end(data), std::begin(dataNew), std::end(dataNew));
            //std::cout << "DataNew(" << width << "): " << dataNew.substr(0,width*3) << std::endl;
            //std::cout << "Data: " << data.data() << std::endl;

            //std::cout <<" Hello There" << std::endl;
        }


        //std::cout <<"Message Received: " <<data<< std::endl;
      }

      udp::socket socket_;
      udp::endpoint remote_endpoint_;
      int width=1, height=1, type = 16;
      boost::array<char, 65507> recv_buffer_;
      std::vector<uchar> data;
      bool receiving = false;
      cv::Mat reconstruction;
};

static bool server = false;
using namespace cv;

int main(int argc, char *argv[])
{
    int choice;
    std::cout << "0 for client, 1 for server: ";
    std::cin >> choice;
    server = choice;
    std::cout << server;

    VideoCapture capture;
    Mat frame;
    //data/smallFace.png
    //
    Mat img = imread("./data/Wayward_Cover.PNG", CV_LOAD_IMAGE_COLOR);
    if(img.empty()){

        img = imread("../../data/Wayward_Cover.PNG", CV_LOAD_IMAGE_COLOR);

        if(img.empty()){
            return -1;
        }
    }
    ;
    boost::asio::io_service io_service;

    if(!server){
    //capture.open("data/transVid.mp4");

        //std::cout << "Hello? " << img.rows<< ":" << img.cols << ":" << img.type()<<std:: endl;
        //std::cout << img.rows<< ":" << img.cols << ":" << img.type();
        UDPClient client(io_service, "localhost", "1337");

        ///This gets the size of the image and puts it into a string data member for sending
        cv::Size sz = img.size();
        int total = sz.width * sz.height * img.channels();
        std::vector<uchar> data(img.ptr(), img.ptr() + total);
        std::string matAsString (data.begin(),data.end());
        //img.data.length();
        ///Debug
        //std::cout << matAsString.length() << std::endl;
        //std::string matAsString = "Lets Do something bold and adventurous tonight";


        ///Set the Control Parameters Width, Height and Image Type
        char control[80];
        memset(control, 0, 80);
        sprintf(control, "ControlWidth%04d", sz.width);
        client.send(control);
        client.send(control);
        memset(control, 0, 80);
        sprintf(control, "ControlHeight%04d",sz.height);
        client.send(control);
        memset(control, 0, 80);
        sprintf(control, "ControlType%02d", img.type());
        client.send(control);
        ///Tells the Server that that incoming messages are for image data
        client.send("New Frame");

        //std::cout <<"Indices: " << sz.width*3 << std::endl;
        ///Visual
        namedWindow( "Preview", CV_WINDOW_AUTOSIZE );
        ///Sends the image row by row and waits for 1 ms before sending the new request
        ///This is where the optimization would happen, sending  max buffer size, and then letting the server deal with the additional space
        for(int i= 0; i<=matAsString.length(); i+= 65507){
            if(matAsString.length()-65507 > i){
                client.send(matAsString.substr(i,65507));
            }
            else{
                client.send(matAsString.substr(i,matAsString.length()%65507));
            }
            cv::waitKey(1);
        }/**/

        imshow("Preview", img);/**/


        //client.send(matAsString);

        waitKey(30);
        client.send("Stop Frame");
        client.send("Stop Frame");///Sometimes, control commands need to be sent twice, I sent the first control command and the Stop Frame twice


        /* ///This is for the Client Side Reconstruction
        std::vector<uchar> vectordata(matAsString.begin(),matAsString.end());
        cv::Mat data_mat(26, 26, 16, vectordata.data());
        cv::imshow("Reconstruction Veri", data_mat);/**/
        /*while(waitKey(500)){
            capture >> frame;
            client.send("Hello, World!");
            if(!frame.empty())
            {
                imshow("frame", frame);
            }
            else
            {
                printf(" --(!) No captured frame -- Break!");
                break;
            }
        }*/
        //client.send("Done");
    }else{


        ///Displayer object will handle displaying the mats
        Displayer display;


        UDPServer server(io_service, display);

        //std::thread displayT(&Displayer::display, &display);
        //std::cout << "Display init" << std::endl;
        //std::thread serviceT(&boost::asio::io_service::run, &io_service);

        ///IO Service needs to be thread so that original handle can update the cv Window
        boost::thread bt(boost::bind(&boost::asio::io_service::run, &io_service));
        //io_service.run();/**/
        //std::cout << "IO service" << std::endl;

        display.display();

    }

    waitKey(0);
    return 0;
}



