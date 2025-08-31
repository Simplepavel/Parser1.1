includes = -L C:\msys64\ucrt64\lib -ltorrent-rasterbar -lws2_32 -lwsock32
files = main.cpp parser.cpp

all:
	g++ $(files) -o main -lcurl $(includes)