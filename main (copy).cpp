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

using boost::asio::ip::udp;
class Displayer{
    public:
        Displayer(){
            cv::namedWindow("Server Display");
            std::cout << "Display Started" << std::endl;
        };
        cv::Mat displayMat;
        void display(){
            std::cout << "Display Started" << std::endl;
            while(true){


                if(!displayMat.empty()){

                    std::cout << "Display Triggered" << std::endl;
                    cv::imshow("Server Display",displayMat);
                }
            }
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
static void startWindow(){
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
}
class UDPServer
{
    public:
      UDPServer(boost::asio::io_service& io_service, Displayer &display)
        : socket_(io_service, udp::endpoint(udp::v4(), 1337))
      {
        currentDisplay = display;
        start_receive();
        startWindow();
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
        //boost::asio::buffer(data_new, bytes_readed);
        if(dataNew.length()<15)
            std::cout << dataNew << std::endl;
        //std::cout << (dataNew.substr(0,9) == "New Frame"?1:0) <<" " << (dataNew.substr(0,10) == "Stop Frame"?1:0) << " "<<receiving << std::endl;
        if(dataNew.substr(0,9) == "New Frame"){
            receiving = true;
            data.clear();
        }
        else if(dataNew.substr(0,10) == "Stop Frame"){
            receiving = false;
            std::cout << data.size() << std::endl;
            //string matAsString (src.begin<unsigned char>(), src.end<unsigned char>());
            //cv::Mat data_mat(26, 26, 16, data.data());
            //imshow("Reconstruction", datamata);

            cv::Mat img = cv::imread("./data/Wayward_Cover.PNG", CV_LOAD_IMAGE_COLOR);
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
            cv::imshow("Reconstruction Veri", reconstruction);

        }
        else if(receiving == true){
            //data.push_back(dataNew);
            data.insert(std::end(data), std::begin(dataNew), std::end(dataNew));
            std::cout << data.data() << std::endl;
            //recv_buffer_.assign(0);

            //std::cout <<" Hello There" << std::endl;
        }


        //std::cout <<"Message Received: " <<data<< std::endl;
      }

      udp::socket socket_;
      udp::endpoint remote_endpoint_;
      boost::array<char, 2028> recv_buffer_;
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
    Mat img = imread("./data/smallFace.png", CV_LOAD_IMAGE_COLOR);
    if(img.empty()){

        img = imread("../../data/smallFace.png", CV_LOAD_IMAGE_COLOR);

        if(img.empty()){
            return -1;
        }
    }
    ;
    boost::asio::io_service io_service;

    if(!server){
    //capture.open("data/transVid.mp4");

        namedWindow( "lena", CV_WINDOW_AUTOSIZE );
        imshow("lena", img);/**/
        //std::cout << "Hello? " << img.rows<< ":" << img.cols << ":" << img.type()<<std:: endl;
        //std::cout << img.rows<< ":" << img.cols << ":" << img.type();
        UDPClient client(io_service, "localhost", "1337");

        //std::string matAsString (im
        cv::Size sz = img.size();
        int total = sz.width * sz.height * img.channels();
        std::cout << "Mat size = " << total << std::endl;

        std::vector<uchar> data(img.ptr(), img.ptr() + total);
        std::string matAsString (data.begin(),data.end());
        //img.data.length();

        std::cout << matAsString.length() << std::endl;
        //std::string matAsString = "Lets Do something bold and adventurous tonight";

        client.send("New Frame");

        /*
        boost::asio::buffer(matAsString, matAsString.size());
        boost::system::error_code ec;
        /**/

        /*for(int i= 0; i<matAsString.length(); i++){
            client.send(matAsString.substr(i,1));
        }*/

        waitKey(30);
        client.send(matAsString);

        waitKey(30);
        client.send("Stop Frame");
        client.send("Stop Frame");
        //Reconstuction Data is accurate
        std::vector<uchar> vectordata(matAsString.begin(),matAsString.end());
        //std::cout << "Conversion: " << (vectordata==data?"True":"False") << std::endl;
        //cv::Mat data_mat(vectordata,0);
        /*std::cout << img.rows << " " << img.cols << std::endl;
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
        client.send("Done");
    }else{

        Displayer display;
        UDPServer server(io_service, display);

        std::thread displayT(&Displayer::display, &display);
        std::cout << "Display init" << std::endl;
        io_service.run();
    }

    waitKey(0);
    return 0;
}



