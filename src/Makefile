CFLAGS := -std=c23 -O2 -g3 -Wall -Wextra -Wpedantic -Wconversion
OUTPUT_OPTION = -MMD -MP -o $@

AR := ar rcs
RANLIB := ranlib

LIB := libstrata.a
OBJECTS := \
	bit.o \
	buffer.o \
	log.o \
	string.o \
	util.o

OS := linux
USE_LUA := 1
USE_LIBNOTIFY := 1

ifeq ($(OS),linux)
POSIX = 1
endif

ifeq ($(POSIX),1)
CPPFLAGS += \
	-D _POSIX_C_SOURCE \
	-D STRATA_IS_POSIX
OBJECTS += \
	os/posix/exec.o \
	os/posix/io.o \
	os/posix/path.o \
	os/posix/socket.o
endif

ifeq ($(OS),linux)
OBJECTS += \
	os/linux/io.o
endif

ifeq ($(USE_LUA),1)
OBJECTS += lua.o
CPPFLAGS += $(shell pkg-config --cflags lua)
LDLIBS += $(shell pkg-config --libs lua)
endif

ifeq ($(USE_LIBNOTIFY),0)
OBJECTS += os/notify.o
else
CPPFLAGS += $(shell pkg-config --cflags libnotify)
LDLIBS += $(shell pkg-config --libs libnotify)
OBJECTS += os/notify_libnotify.o
endif

.PHONY: all clean
all: $(LIB)
$(LIB): $(OBJECTS)
	$(AR) $@ $^
	$(RANLIB) $@
clean:
	rm -f $(LIB) $(OBJECTS) $(OBJECTS:.o=.d)

-include $(OBJECTS:.o=.d)
