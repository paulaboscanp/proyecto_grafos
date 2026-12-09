all:
	g++ -std=c++11 -Wall -Wextra src/main.cpp -o bin/programa

run:
	./bin/programa

clean:
	rm -f bin/programa