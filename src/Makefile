CFLAGS := -std=c17 -O2 -g3 -Wall -Wextra -Wpedantic -Wconversion
OUTPUT_OPTION = -MMD -MP -o $@

AR := ar rcs
RANLIB := ranlib

LIB := libstrata.a
OBJECTS := \
	log.o \
	string.o \
	util.o

OS := posix

ifeq ($(OS),posix)
OBJECTS += \
	os/posix/io.o \
	os/posix/path.o
endif

.PHONY: all clean
all: $(LIB)
$(LIB): $(OBJECTS)
	$(AR) $@ $^
	$(RANLIB) $@
clean:
	rm -f $(LIB) $(OBJECTS) $(OBJECTS:.o=.d)

-include $(OBJECTS:.o=.d)
