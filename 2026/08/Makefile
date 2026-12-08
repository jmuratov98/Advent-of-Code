SOURCES := $(wildcard *.c)
OBJECTS := $(SOURCES:.c=.o)
HEADERS := $(wildcard *.h)
TARGETS := main

COMMON   := -O2 -Wall -Wno-narrowing -DNDEBUG -std=gnu23
CFLAGS   := $(CFLAGS) $(COMMON)
CC       := gcc-16
LD       := $(CC)
LDLIBS   := -lm

all : $(TARGETS)
.PHONY : all

debug : CFLAGS += -g -DDEBUG=1 -U NDEBUG
debug : $(TARGETS)
.PHONY : debug

$(OBJECTS) : %.o : %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGETS) : $(OBJECTS)
	$(LD) -o $@ $^ $(LDLIBS)

.PHONY : clean
clean :
	rm -f $(OBJECTS) $(TARGETS) output
