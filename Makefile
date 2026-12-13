CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra

wiki: $(wildcard src/*.cpp) $(wildcard src/*.h)
	$(CXX) $(CXXFLAGS) src/*.cpp -o wiki

clean:
	rm -f wiki
