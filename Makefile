subdirs := src tests

.PHONY: all clean check
all clean:
	for x in $(subdirs); do \
		$(MAKE) -C $$x $@ || exit; \
	done
check: all
	$(MAKE) -C tests/ $@
