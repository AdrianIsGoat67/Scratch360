DEVKITXENON ?= /usr/local/xenon

TARGET  := scratch360
CC      := $(DEVKITXENON)/bin/xenon-gcc
OBJCOPY := $(DEVKITXENON)/bin/xenon-objcopy

CFLAGS  := -O2 -DXENON -m32 -mcpu=cell -mtune=cell -mpowerpc64 -fno-pic \
           -I$(DEVKITXENON)/usr/include
LDFLAGS := -m32 -n -T $(DEVKITXENON)/app.lds \
           -L$(DEVKITXENON)/xenon/lib/32 -L$(DEVKITXENON)/usr/lib
LIBS    := -lxenon -lm

SRCS := $(wildcard *.c)
OBJS := $(SRCS:.c=.o)

all: $(TARGET).elf32

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET).elf: $(OBJS)
	$(CC) -o $@ $(OBJS) $(LDFLAGS) $(LIBS)

$(TARGET).elf32: $(TARGET).elf
	$(OBJCOPY) -O elf32-powerpc --adjust-vma 0x80000000 $< $@

clean:
	rm -f *.o *.elf *.elf32
