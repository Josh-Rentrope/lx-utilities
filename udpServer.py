import socket
import pygtk
import numpy as np
import cv2
#from cv2 import cv

height = 1
width = 1
imgtype = 16
channels = 3
dataImg = ""
receiving = False 

UDP_IP = "127.0.0.1"
UDP_PORT = 1338
UDP_SEND = 1337

sock = socket.socket(socket.AF_INET, # Internet
                     socket.SOCK_DGRAM) # UDP
sock.bind((UDP_IP, UDP_PORT))

#MESSAGE = "Echo Hello World"
#socksend = socket.socket(socket.AF_INET, socket.SOCK_DGRAM) # UDP
#socksend.sendto(bytes(MESSAGE), (UDP_IP, UDP_SEND))


#cv2.startWindowThread()
while True:
	data, addr = sock.recvfrom(65507) # buffer size is 1024 bytes
	if(data[0:7] == "Control"):
		if(data[7:12] == "Width"):
			width = int(float(data[12:16]))
		if(data[7:13] == "Height"):
			height = int(float(data[13:17]))
		if(data[7:11] == "Type"):
			imgtype = int(float(data[11:13]))
	elif(data[0:9] == "New Frame"):
		receiving = True
		dataImg = ""
	elif(data[0:10] == "Stop Frame"):
		receiving = False
		image = np.fromstring(dataImg[0:(height*width*channels)], np.uint8).reshape( height, width, channels)
		
		cv2.imshow('Reconstruction Python', image)
		#image = cv2.cvtColor(image, cv2.cv.CV_BGR2RGB))
	elif(receiving == True):
		dataImg+= data
		
    #print "received message:", data
	#dataImg += data
