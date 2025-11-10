CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
RAYLIB_FLAGS = -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreAudio -framework CoreVideo

# Rule to build an executable from .cpp
%: %.cpp
	$(CXX) $(CXXFLAGS) -o $@ $< $(RAYLIB_FLAGS)

