all:
	cc -Wall miki.c -lpthread -o miki.out

clean:
	rm -f miki.out