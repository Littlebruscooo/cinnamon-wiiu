# Smoke-test build for the wut/devkitPPC toolchain.
# Requires DEVKITPRO and DEVKITPPC to be set (the devkitpro/devkitppc container sets them).
TARGET      := cinnamon-smoke
BUILD       := build
SOURCES     := src
INCLUDES    :=
DATA        :=
APP_NAME      := Cinnamon Wii U Smoke Test
APP_SHORTNAME := CinnamonSmoke
APP_AUTHOR    := Cinnamon Wii U

OFILES := main.o
vpath %.c src

all: $(TARGET).wuhb

$(TARGET).elf: $(OFILES)

include $(DEVKITPRO)/wut/share/wut_rules

# Keep the RPX and ELF so they can be uploaded (make would otherwise delete them as intermediates).
.PRECIOUS: $(TARGET).rpx $(TARGET).elf
