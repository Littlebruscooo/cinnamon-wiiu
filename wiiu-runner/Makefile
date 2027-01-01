# Cinnamon Wii U runner, stage 2 (launch test). Built with devkitPPC + wut.
TARGET      := cinnamon-wiiu
BUILD       := build
SOURCES     := src
INCLUDES    :=
DATA        :=
APP_NAME      := Cinnamon Wii U
APP_SHORTNAME := Cinnamon
APP_AUTHOR    := Cinnamon Wii U

OFILES := main.o wiiu_log.o data_win.o binary_reader.o log.o stb_ds_impl.o
vpath %.c src core

all: $(TARGET).wuhb

$(TARGET).elf: $(OFILES)

.PRECIOUS: $(TARGET).rpx $(TARGET).elf

include $(DEVKITPRO)/wut/share/wut_rules
