TARGET := ReturnOfeShop
BUILD := build
SOURCES := source
include $(DEVKITARM)/3ds_rules
ARCH := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
LIBS := -lcitro2d -lcitro3d -lctru -lm
all: $(TARGET).3dsx
$(TARGET).3dsx: $(TARGET).elf
$(TARGET).elf: $(addprefix $(BUILD)/,$(notdir $(SOURCES:=.o)))
include $(DEVKITARM)/3ds_rules
clean:
	rm -rf $(BUILD) $(TARGET).3dsx $(TARGET).elf