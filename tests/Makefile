CC      := gcc
CFLAGS  := -I../include -Wall -O2
LIBS    := -lcrypto

all: test_sha256 test_wallet

test_sha256: test_sha256.c
	$(CC) $(CFLAGS) $< -o $@ $(LIBS)

test_wallet: test_wallet.c
	$(CC) $(CFLAGS) $< -o $@ -lsecp256k1 -lcrypto

.PHONY: clean
clean:
	rm -f test_sha256 test_wallet
