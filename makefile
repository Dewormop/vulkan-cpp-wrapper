all: compile run
compile:
	g++ main.cpp -o main -std=c++23 -lvulkan -lglfw
run:
	./main
