EXAMPLES := $(sort $(wildcard examples/*))

all clean: $(EXAMPLES)

$(EXAMPLES):
	$(MAKE) -C $@ $(MAKECMDGOALS)

.PHONY: all clean $(EXAMPLES)
