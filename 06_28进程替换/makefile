.PHNOY:all
all:other_exe.exe mycommand.exe 


mycommand.exe:mycommand.c
	gcc -o $@ $^ -std=c99

other_exe.exe:other_exe.cpp 
	g++ -o $@ $^ -std=c++11

.PHNOY:clean
clean:
	rm -rf mycommand.exe other_exe.exe
