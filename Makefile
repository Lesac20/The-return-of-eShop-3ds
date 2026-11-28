
TARGET := ReturnOfeShop
BUILD := build
SOURCES := source
INCLUDES := include

include $(DEVKITARM)/3ds_rules

.PHONY: all clean

all: $(TARGET).3dsx

$(TARGET).3dsx: $(TARGET).elf

$(TARGET).elf: $(BUILD)/main.o

$(BUILD)/main.o: source/main.c
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD) $(TARGET).3dsx $(TARGET).elf
