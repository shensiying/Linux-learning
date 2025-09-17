.PHNOY:all
all:main.exe client.exe

main.exe : main.cpp
	g++ -o $@ $^ -std=c++11 -ljsoncpp

client.exe : client.cpp
	g++ -o $@ $^ -std=c++11 -ljsoncpp

.PHNOY:clean
clean:
	rm -rf main.exe