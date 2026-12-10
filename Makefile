CC = gcc
CFLAGS = -Wall -Wextra -std=c99
OBJS = main.o stack.o sort.o file_io.o
BENCHMARK_OBJS = benchmark.o sort.o
GENERATE_OBJS = generate_test_data.o

all: lab3 benchmark generate_test_data

lab3: $(OBJS)
	$(CC) $(CFLAGS) -o lab3 $(OBJS)

benchmark: $(BENCHMARK_OBJS)
	$(CC) $(CFLAGS) -o benchmark $(BENCHMARK_OBJS)

generate_test_data: $(GENERATE_OBJS)
	$(CC) $(CFLAGS) -o generate_test_data $(GENERATE_OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o lab3 benchmark generate_test_data test_data_*.txt benchmark_results.csv benchmark_plot.png