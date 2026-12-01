CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinc
BUILD_DIR = build
INTEGRAL_DLL = $(BUILD_DIR)/integral.dll
PRIMES_DLL = $(BUILD_DIR)/primes.dll
INTEGRAL_IMPORT = $(BUILD_DIR)/libintegral.dll.a
PRIMES_IMPORT = $(BUILD_DIR)/libprimes.dll.a

.PHONY: all clean

all: $(BUILD_DIR)/program1.exe $(BUILD_DIR)/program2.exe

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(INTEGRAL_DLL): src/integral.c inc/integral.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -DINTEGRAL_BUILD_DLL -shared -o $@ src/integral.c -Wl,--out-implib,$(INTEGRAL_IMPORT) -lm

$(PRIMES_DLL): src/primes.c inc/primes.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -DPRIMES_BUILD_DLL -shared -o $@ src/primes.c -Wl,--out-implib,$(PRIMES_IMPORT)

$(BUILD_DIR)/program1.exe: src/program1.c inc/integral.h inc/primes.h $(INTEGRAL_DLL) $(PRIMES_DLL)
	$(CC) $(CFLAGS) -o $@ src/program1.c -L$(BUILD_DIR) -lintegral -lprimes -lm

$(BUILD_DIR)/program2.exe: src/program2.c $(INTEGRAL_DLL) $(PRIMES_DLL)
	$(CC) $(CFLAGS) -o $@ src/program2.c

clean:
	rm -rf $(BUILD_DIR)
