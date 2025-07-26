.PHNOY:all
all:client.exe server.exe

client.exe:client.cpp
	g++ -o $@ $^ -std=c++11

server.exe:server.cpp
	g++ -o $@ $^ -std=c++11

.PHNOY:clean
clean:
	rm -rf *.exe 