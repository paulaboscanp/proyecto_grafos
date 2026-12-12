all:
	mkdir -p bin
	g++ -std=c++11 -Wall -Wextra src/main.cpp -o bin/programa

run:
	./bin/programa

test:
	mkdir -p bin
	g++ -std=c++11 -Wall -Wextra -g -fsanitize=address,undefined src/pruebas.cpp -o bin/pruebas
	./bin/pruebas

clean:
	rm -f bin/programa bin/pruebas