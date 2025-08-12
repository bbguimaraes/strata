subdirs := src

.PHONY: all clean
all clean:
	for x in $(subdirs); do \
		$(MAKE) -C $$x $@ || exit; \
	done
