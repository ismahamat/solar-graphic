CXX := clang++
TARGET := solar

SRC := $(wildcard src/*.cpp) external/tiny_obj_loader.cc
OBJ := $(SRC:.cpp=.o)
OBJ := $(OBJ:.cc=.o)

PKG_CFLAGS := $(shell pkg-config --cflags glew glut glm)
PKG_LIBS := $(shell pkg-config --libs glew glut glm gl)

CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -Wno-unused-function -O2 -Iexternal $(PKG_CFLAGS)
LDFLAGS := $(PKG_LIBS)

ifeq ($(shell uname),Darwin)
PKG_CFLAGS := $(shell pkg-config --cflags glew glm)
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -Wno-unused-function -DGL_SILENCE_DEPRECATION -O2 -Iexternal $(PKG_CFLAGS)
LDFLAGS := $(shell pkg-config --libs glew glm) -framework OpenGL -framework GLUT
endif

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $@ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

%.o: %.cc
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(OBJ)
