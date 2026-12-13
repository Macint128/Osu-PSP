TARGET = osu-lazer-psp
OBJS = src/main.o src/game.o src/input.o src/renderer.o src/timing.o \
       src/beatmap.o src/osu_parser.o src/osz_loader.o src/mania_ruleset.o \
       src/basic_mode.o src/catch_mode.o src/audio.o src/config.o

INCDIR = include
CFLAGS = -G0 -Wall -Wextra -O2
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
ASFLAGS = $(CFLAGS)

LIBDIR =
LDFLAGS =
LIBS = -lpspgum -lpspgu -lpsprtc -lpspaudio -lpspctrl -lpspdebug -lpspkernel

EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = osu!lazer PSP - Community Native Client
PSP_EBOOT_ICON = NULL
PSP_EBOOT_PIC1 = NULL
PSP_LARGE_MEMORY = 1

PSPSDK=$(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
