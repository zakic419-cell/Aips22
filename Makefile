EE_BIN = keyboard.elf
IRX = ps2dev9 netman smap iomanX fileXio usbd bdm bdmfs_fatfs usbmass_bd
EE_OBJS = main.o $(IRX:=_irx.o)

EE_CFLAGS += -Wno-error -Wno-poisoning-system-call
EE_INCS += -I$(PS2SDK)/ports/include
EE_LDFLAGS += -L$(PS2SDK)/ports/lib
EE_LIBS = -lwolfssl -lps2ip -lnetman -lfileXio -lpatches -ldebug -lpad

include $(PS2SDK)/samples/Makefile.pref
include $(PS2SDK)/samples/Makefile.eeglobal

all: $(EE_BIN)

%_irx.c: $(PS2SDK)/iop/irx/%.irx
	$(PS2SDK)/bin/bin2c $< $@ $*_irx
