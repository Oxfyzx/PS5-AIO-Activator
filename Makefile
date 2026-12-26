# Build target for the public PS5 Payload SDK.
PS5_PAYLOAD_SDK ?=
ifeq ($(strip $(PS5_PAYLOAD_SDK)),)
$(error PS5_PAYLOAD_SDK is not set)
endif

include $(PS5_PAYLOAD_SDK)/toolchain/prospero.mk

ELF := PS5-AIO-Activator.elf
CFLAGS := -Wall -Werror -O2

.PHONY: all clean
all: $(ELF)

$(ELF): src/main.c
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f $(ELF) SHA256SUMS.txt
