CC = gcc
CFLAGS = -W -Wall -Wextra -pedantic
OBJS = main.o buffer.o fileio.o tomoritett.o rle.o checksum.o archive.o stats.o

tomorito: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

main.o: buffer.h fileio.h archive.h rle.h stats.h tomoritett.h
buffer.o: buffer.h
fileio.o: fileio.h buffer.h
tomoritett.o: tomoritett.h
rle.o: rle.h tomoritett.h
checksum.o: checksum.h tomoritett.h
archive.o: archive.h checksum.h tomoritett.h
stats.o: stats.h

clean:
	rm -f $(OBJS) tomorito

.PHONY: clean
