all: compile run
compile:
	g++ main.cpp -o main -std=c++23 -lvulkan-1 -lglfw3 -lgdi32
run:
	./main
