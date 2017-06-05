#ifndef CPPPIECE_H
#define CPPPIECE_H

#include "UDPDefs.h"

#include <opencv2/core/core.hpp>
class CPPPiece
{
    public:
        CPPPiece(UDPClient* clie, UDPServer* serv);
        virtual ~CPPPiece();
        void sendImage(cv::Mat image);
    protected:
        cv::Size sz;
        UDPClient* client;
        UDPServer* server;
    private:
};

int notMain();

#endif // CPPPIECE_H
