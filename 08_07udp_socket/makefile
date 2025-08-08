.PHNOY:all
all:udpclient.exe udpserver.exe

udpclient.exe:udpclient.cpp
	g++ -o udpclient.exe udpclient.cpp -std=c++11 -lpthread

udpserver.exe:main.cpp
	g++ -o udpserver.exe main.cpp -std=c++11

.PHNOY:clean
clean:
	rm -rf *.exe