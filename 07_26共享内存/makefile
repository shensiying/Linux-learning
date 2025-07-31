.PHNOY:all
all:processa.exe processb.exe

processa.exe:processa.cpp
	g++ -o $@ $^ -std=c++11

processb.exe:processb.cpp
	g++ -o $@ $^ -std=c++11


.PHNOY:clean
clean:
	rm -rf *.exe