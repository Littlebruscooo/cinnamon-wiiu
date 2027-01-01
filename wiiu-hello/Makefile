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

%.o: %.c
	$(CC) $(CFLAGS) -I$(DEVKITPRO)/wut/include -c $< -o $@

include $(DEVKITPRO)/wut/share/wut_rules
