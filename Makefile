CC  = gcc
CXX = g++
ASM = nasm
LD  = mold

WARNFLAGS = -Wall -Wextra -Wshadow -Wundef -Wcast-align -Wpointer-arith \
            -Wwrite-strings -Wredundant-decls -Wmissing-declarations

INCLUDE = -I ./include -I ./arch/include -I ./drivers/include
CFLAGS   = -m32 -ffreestanding -fno-stack-protector -fno-pic -fno-pie \
           -mgeneral-regs-only -O2 $(WARNFLAGS)  $(INCLUDE)
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti -fno-use-cxa-atexit \
           -fno-threadsafe-statics -Wnull-dereference -g
ASMFLAGS = -f elf32
LDFLAGS  = -m elf_i386 -static --omagic --image-base=0x100000 -e _start

ASMFILES := $(shell find . -path ./build -prune -o -name '*.s' -print | sed 's|^\./||')
CFILES   := $(shell find . -path ./build -prune -o -name '*.c' -print | sed 's|^\./||')
CPPFILES := $(shell find . -path ./build -prune -o -name '*.cpp' -print | sed 's|^\./||')

HEADERS := $(shell find include -name '*.h' -o -name '*.hpp')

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
	qemu-system-i386 -cdrom $(ISO) -no-reboot -no-shutdown -smp 4 \
		-debugcon stdio 2>&1 | { \
			log=$$(mktemp); \
			cat > "$$log"; \
			cp "$$log" log.log; \
			rm -f "$$log"; \
		}

.PHONY: all clean run
format:
	clang-format -i $(CFILES) $(CPPFILES) $(HEADERS)
lint:
	cppcheck --enable=warning,style,performance,portability \
		--platform=unix32 --std=c++17 --suppress=missingIncludeSystem \
		$(INCLUDE) $(CFILES) $(CPPFILES)
	clang-tidy $(CFILES) $(CPPFILES) -- \
		-m32 -ffreestanding -fno-exceptions -fno-rtti $(INCLUDE)