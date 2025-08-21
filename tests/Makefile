CPPFLAGS := -I include
CFLAGS := -std=c23 -O2 -g3 -Wall -Wextra -Wpedantic -Wconversion
LDFLAGS := -L ../src
LDLIBS := -lstrata
OUTPUT_OPTION = -MMD -MP -o $@

LIB = ../src/libstrata.a
TESTS := \
	bit \
	buffer \
	log \
	path \
	string

.PHONY: all clean check
all: $(TESTS)
clean:
	rm -f $(TESTS)
check: $(TESTS)
	for x in $(TESTS); do echo "$$x"; "./$$x" || exit; done
$(TESTS): $(LIB)

-include $(addsuffix .d, $(OBJECTS))
