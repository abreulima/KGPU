CXX			:= g++
CXXFLAGS	:= -Iinclude -std=c++23
LDFLAGS 	:= -Llib
LIBS		:= -lwgpu_native -lglfw -ldl -lpthread

all:
	$(CXX) $(CXXFLAGS) glfw3webgpu.c main.cpp $(LDFLAGS) $(LIBS) -o main

clean:
	rm -f main
