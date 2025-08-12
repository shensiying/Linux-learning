.PHNOY:all
all:tcpserver.exe tcpclient.exe

tcpserver.exe:servercal.cpp
	g++ -o $@ $^ -std=c++11

tcpclient.exe:tcpclient.cpp
	g++ -o $@ $^ -std=c++11

.PHNOY:clean
clean:
	rm -rf *.exe;