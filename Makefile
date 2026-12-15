CC  = gcc
CXX = g++
ASM = nasm
LD  = mold

CFLAGS = -m32 -ffreestanding -fno-stack-protector -fno-pic -fno-pie -mgeneral-regs-only -O2 -Wall -Wextra -I ./include
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti -fno-use-cxa-atexit -fno-threadsafe-statics
ASMFLAGS = -f elf32
LDFLAGS  = -m elf_i386 -static --omagic --image-base=0x100000 -e _start

ASMFILES := $(shell find . -path ./build -prune -o -name '*.s' -print | sed 's|^\./||')
CFILES   := $(shell find . -path ./build -prune -o -name '*.c' -print | sed 's|^\./||')
CPPFILES := $(shell find . -path ./build -prune -o -name '*.cpp' -print | sed 's|^\./||')

BUILD_DIR = build
ISO_DIR   = $(BUILD_DIR)/isofiles
OBJS = $(patsubst %.s, $(BUILD_DIR)/%.o, $(ASMFILES)) \
       $(patsubst %.c, $(BUILD_DIR)/%.o, $(CFILES)) \
       $(patsubst %.cpp, $(BUILD_DIR)/%.o, $(CPPFILES))

TARGET = $(BUILD_DIR)/kernel.bin
ISO    = $(BUILD_DIR)/kernel.iso

all: $(ISO)

$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(LD) $(LDFLAGS) -o $@ $(OBJS)


$(ISO): $(TARGET) boot/grub/grub.cfg
	@mkdir -p $(ISO_DIR)/boot/grub
	cp $(TARGET) $(ISO_DIR)/boot/kernel.bin
	cp boot/grub/grub.cfg $(ISO_DIR)/boot/grub/grub.cfg
	grub-mkrescue -o $(ISO) $(ISO_DIR)

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: %.s
	@mkdir -p $(dir $@)
	$(ASM) $(ASMFLAGS) $< -o $@

clean:
	rm -rf $(BUILD_DIR)


run: $(ISO)
	qemu-system-i386 -cdrom $(ISO) -d int,cpu_reset -no-reboot -no-shutdown 

.PHONY: all clean run
clean:
	rm -rf ./build