CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinc
BUILD_DIR = build
GCF_DLL = $(BUILD_DIR)/gcf.dll
TRANSLATION_DLL = $(BUILD_DIR)/translation.dll
GCF_IMPORT = $(BUILD_DIR)/libgcf.dll.a
TRANSLATION_IMPORT = $(BUILD_DIR)/libtranslation.dll.a

.PHONY: all clean

all: $(BUILD_DIR)/program1.exe $(BUILD_DIR)/program2.exe

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(GCF_DLL): src/gcf.c inc/gcf.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -DGCF_BUILD_DLL -shared -o $@ src/gcf.c -Wl,--out-implib,$(GCF_IMPORT)

$(TRANSLATION_DLL): src/translation.c inc/translation.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -DTRANSLATION_BUILD_DLL -shared -o $@ src/translation.c -Wl,--out-implib,$(TRANSLATION_IMPORT)

$(BUILD_DIR)/program1.exe: src/program1.c inc/gcf.h inc/translation.h $(GCF_DLL) $(TRANSLATION_DLL)
	$(CC) $(CFLAGS) -o $@ src/program1.c -L$(BUILD_DIR) -lgcf -ltranslation

$(BUILD_DIR)/program2.exe: src/program2.c $(GCF_DLL) $(TRANSLATION_DLL)
	$(CC) $(CFLAGS) -o $@ src/program2.c

clean:
	rm -rf $(BUILD_DIR)
