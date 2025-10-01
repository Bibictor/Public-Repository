BIN_FILES = servidor cliente1 cliente2 cliente3 cliente4
libreria = libclaves.so

CC = gcc

CFLAGS = -Wall -g -fPIC
LDFLAGS = -L$(INSTALL_PATH)/lib/
LDLIBS = -lpthread

all: $(BIN_FILES) $(libreria)
.PHONY: all

servidor: servidor-sock.o claves.o
	$(CC) $(CFLAGS) $(LDFLAGS) $^ $(LDLIBS) -o $@

cliente1: app-cliente1.o $(libreria)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -L. -lclaves $(LDLIBS) -o $@

cliente2: app-cliente2.o $(libreria)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -L. -lclaves $(LDLIBS) -o $@

cliente3: app-cliente3.o $(libreria)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -L. -lclaves $(LDLIBS) -o $@

cliente4: app-cliente4.o $(libreria)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -L. -lclaves $(LDLIBS) -o $@

$(libreria): proxy-sock.o
	$(CC) -shared -o libclaves.so proxy-sock.o


%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(BIN_FILES) *.o $(libreria) storage.dat


.SUFFIXES:
.PHONY: clean
