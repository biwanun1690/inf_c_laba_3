.PHONY: all clean

all: lab3 benchmark generate_test_data

clean:
	rm -rf lab3 benchmark generate_test_data *.o *.exe test_data results benchmark_results.csv benchmark_plot.png

main.o: main.c
	gcc -c -o main.o main.c

stack.o: stack.c
	gcc -c -o stack.o stack.c

sort.o: sort.c
	gcc -c -o sort.o sort.c

file_io.o: file_io.c
	gcc -c -o file_io.o file_io.c

benchmark.o: benchmark.c
	gcc -c -o benchmark.o benchmark.c

generate_test_data.o: generate_test_data.c
	gcc -c -o generate_test_data.o generate_test_data.c

lab3: main.o stack.o sort.o file_io.o
	gcc -o lab3 main.o stack.o sort.o file_io.o

benchmark: benchmark.o stack.o sort.o
	gcc -o benchmark benchmark.o stack.o sort.o -lm

generate_test_data: generate_test_data.o
	gcc -o generate_test_data generate_test_data.o