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
#include "UDPDefs.h"
#include "CPPPiece.h"


static bool server = false;
using namespace cv;

int main(int argc, char *argv[])
{

    notMain();

    return 0;
}



