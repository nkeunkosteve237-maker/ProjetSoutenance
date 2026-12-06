CXX = g++
CXXFLAGS = -std=c++17 -Wall -Isrc -I.
LIBS = -lsfml-graphics -lsfml-window -lsfml-system

# compile le programme : make
jeu: main.cpp *.h src/*.h
	$(CXX) $(CXXFLAGS) main.cpp -o jeu $(LIBS)

# lance les tests unitaires : make test
test: jeu
	./jeu test

clean:
	rm -f jeu
