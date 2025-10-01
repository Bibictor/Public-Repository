BIN_FILES = servidor cliente1 cliente2 cliente3 cliente4
libreria = libclaves.so

CC = gcc
RPCGEN = rpcgen

CPPFLAGS = -D_REENTRANT
CFLAGS = -Wall -g -fPIC -I/usr/include/tirpc
LDFLAGS = -L$(INSTALL_PATH)/lib/
LDLIBS = -lpthread -ltirpc

RPC_GEN_FILES = claves_rpc.h claves_rpc_xdr.c claves_rpc_clnt.c claves_rpc_svc.c


all: $(RPC_GEN_FILES) $(BIN_FILES) $(libreria)
.PHONY: all

rpcgen: $(RPC_GEN_FILES)

$(RPC_GEN_FILES): claves_rpc.x
	$(RPCGEN) -N -M claves_rpc.x


servidor: servidor-rpc.o claves.o claves_rpc_svc.o claves_rpc_xdr.o
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(libreria): proxy-rpc.o claves_rpc_clnt.o claves_rpc_xdr.o
	$(CC) $(CPPFLAGS) $(CFLAGS) -shared -o $@ $^

cliente1: app-cliente1.o $(libreria)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) $< -L. -lclaves $(LDLIBS) -o $@
cliente2: app-cliente2.o $(libreria)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) $< -L. -lclaves $(LDLIBS) -o $@
cliente3: app-cliente3.o $(libreria)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) $< -L. -lclaves $(LDLIBS) -o $@
cliente4: app-cliente4.o $(libreria)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) $< -L. -lclaves $(LDLIBS) -o $@


%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@
clean:
	rm -f $(BIN_FILES) *.o $(libreria) storage.dat $(RPC_GEN_FILES) *~

.SUFFIXES:
.PHONY: clean