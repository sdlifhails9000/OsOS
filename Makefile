PREFIX = build
SRC_DIR = src

CC = x86_64-elf-gcc
CFLAGS = -g -MMD -MP -fPIC -fPIE -ffreestanding -nostdlib

INC = src
CFLAGS += $(INC:%=-I%)

WARNS = all extra error
CFLAGS += $(WARNS:%=-W%)

CSTD = gnu11
CFLAGS += -std=$(CSTD)

# I might've accidently compiled the cross compiler without setting the sysroot.
LDFLAGS = -g -ffreestanding -nostdlib -fPIC -fPIE --sysroot=$$HOME/.local/opt/gcc-15.1.0

override LINKER_SCRIPT = linker.ld
LDFLAGS += -T$(LINKER_SCRIPT)

override C_SRCS = $(wildcard $(SRC_DIR)/**/*.c $(SRC_DIR)/*.c)
override AS_SRCS = $(wildcard $(SRC_DIR)/**/*.S $(SRC_DIR)/*.S)

SRCS = $(C_SRCS) $(AS_SRCS)
override OBJS = $(patsubst $(SRC_DIR)/%, $(PREFIX)/%.o, $(SRCS))
override DEPS = $(patsubst $(SRC_DIR)/%, $(PREFIX)/%.d, $(SRCS))

OUTPUT = $(PREFIX)/kernel_img.bin

all: $(OUTPUT)

$(OUTPUT): $(OBJS) | $(LINKER_SCRIPT)
	$(CC) $(LDFLAGS) -o $@ $^ -lgcc

-include $(DEPS)

$(PREFIX)/%.c.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c -o $@ $<

$(PREFIX)/%.S.o: $(SRC_DIR)/%.S
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -DASM_FILE -c -o $@ $<

.PHONY: clean
clean:
	-$(RM) -r $(OUTPUT) $(OBJS) $(DEPS)

