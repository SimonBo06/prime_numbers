sieve:
	gcc main.c src/io.c -lm -pthread -O3 -o ./bin/sieve

clean:
	rm ./bin/*