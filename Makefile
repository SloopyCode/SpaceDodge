ARCH       ?= aarch64-none-elf
CC         := $(ARCH)-gcc
CXX        := $(ARCH)-g++
LD         := $(ARCH)-ld
# Path to the [REDACTED] OS folder
OS_PATH ?= ../os

# Executable name
EXEC_NAME ?= dodge


STDINC ?= $(OS_PATH)/shared/
STDLIB ?= $(OS_PATH)/shared/libshared.a
CFLAGS ?= -ffreestanding -nostdlib -std=c99 -I$(STDINC) -Isrc/ -O0
FS_DIR  ?= $(OS_PATH)/fs/redos/user
FS_PATH ?= $(FS_DIR)/$(EXEC_NAME).red

SOURCES = $(shell find SRC -name '*.c')
OBJECTS = $(patsubst SRC/%.c,BUILD/.o/%.o,$(SOURCES))

.PHONY: all clean dump package run

all: clean $(EXEC_NAME) package run

$(EXEC_NAME): $(OBJECTS)
	mkdir -p BUILD/$(EXEC_NAME).red
	$(LD) -T SRC/PACKAGE/LINKER.LD -o BUILD/$(EXEC_NAME).red/$(EXEC_NAME).elf $(OBJECTS) $(STDLIB)

BUILD/.o/%.o: SRC/%.c
	mkdir -p BUILD
	mkdir -p BUILD/.o
	$(CC) $(CFLAGS) -c $< -o $@

package:
	mkdir -p BUILD/$(EXEC_NAME).red
	if [ -d "SRC/resources" ]; then cp -r SRC/resources BUILD/$(EXEC_NAME).red/; fi
	cp -r BUILD/$(EXEC_NAME).red $(FS_DIR)/
	cp SRC/PACKAGE/package.info $(FS_PATH)/

install: $(EXEC_NAME)
	mkdir -p $(FS_DIR)
	cp -r BUILD/$(EXEC_NAME).red $(FS_DIR)/

run: all
	(cd $(OS_PATH); ./createfs; ./run_virt)

clean:
	rm -f $(OBJECTS)
	rm -rf BUILD/$(EXEC_NAME).red

dump: $(EXEC_NAME)
	$(ARCH)-objdump -D BUILD/$(EXEC_NAME).red/$(EXEC_NAME).elf > dump
