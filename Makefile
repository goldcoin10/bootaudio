TARGET = BOOTX64.EFI
SRCS = $(wildcard src/*.c)

include uefi/Makefile

CFLAGS += -std=c23