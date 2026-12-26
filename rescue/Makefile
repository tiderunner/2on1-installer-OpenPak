# OpenPak HOME rescue payload. Needs devkitARM and the hekate sources:
#   make HEKATE=/path/to/hekate
ifeq ($(strip $(DEVKITARM)),)
$(error "Please set DEVKITARM in your environment")
endif
include $(DEVKITARM)/base_rules

HEKATE ?= ../hekate
IPL_LOAD_ADDR := 0x40008000
TARGET := openpak-home-rescue
BUILD := build
BDK := $(HEKATE)/bdk
BL := $(HEKATE)/bootloader

VPATH := . $(BDK) $(BL) $(BL)/gfx $(BL)/libs/fatfs $(wildcard $(BDK)/*/) $(wildcard $(BDK)/*/*/)

OBJS := start exception_handlers main heap gfx \
	bpmp ccplex clock di i2c irq timer mc sdram minerva smmu \
	gpio pinmux pmc se tsec uart fuse kfuse \
	sdmmc sdmmc_driver emmc sd bq24193 max17050 max7762x max77620-rtc hw_init \
	btn touch util sprintf diskio ff ffunicode ffsystem
OBJS := $(addprefix $(BUILD)/, $(addsuffix .o, $(OBJS)))

DEFINES := -DIPL_LOAD_ADDR=$(IPL_LOAD_ADDR) -DBDK_MALLOC_NO_DEFRAG \
	-DGFX_INC='"$(abspath $(BL))/gfx/gfx.h"' -DFFCFG_INC='"$(abspath $(BL))/libs/fatfs/ffconf.h"'
ARCH := -march=armv4t -mtune=arm7tdmi -mthumb -mthumb-interwork
CFLAGS := $(ARCH) -O2 -Wall -Wno-array-bounds -Wno-stringop-overflow -Wno-stringop-overread -nostdlib \
	-ffunction-sections -fdata-sections -fomit-frame-pointer -fno-inline -std=gnu11 $(DEFINES)
LDFLAGS := $(ARCH) -nostartfiles -lgcc -Wl,--nmagic,--gc-sections -Xlinker --defsym=IPL_LOAD_ADDR=$(IPL_LOAD_ADDR)
INC := -I. -I$(BDK) -I$(BL)

.PHONY: all clean
all: $(TARGET).bin

$(TARGET).bin: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -S -O binary $< $@
	@size=$$(wc -c < $@); echo "payload: $$size bytes"; test $$size -le 196608

$(BUILD)/$(TARGET).elf: $(OBJS)
	$(CC) $(LDFLAGS) -T $(BL)/link.ld $^ -o $@

$(BUILD)/%.o: %.c | $(BUILD)
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

$(BUILD)/%.o: %.S | $(BUILD)
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

$(BUILD)/main.o: art.h

$(BUILD):
	mkdir -p $(BUILD)

clean:
	rm -rf $(BUILD) $(TARGET).bin
