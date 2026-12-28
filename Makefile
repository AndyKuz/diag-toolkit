# CHEAT SHEET:
#
# target: prereqs
# 	command
#
# $@     -> the target name
# $<     -> the first prereq
# $^     -> all prereqs
# %      -> wildcard in pattern rule (like * in regex?)
# .PHONY -> file that aren't test files (ex. clean or test) 
	

# CHEAT SHEET PART 2:
# CC      -> convention for C compiler we use gcc
# CFLAGS  -> compiler flags
# 	-std=c11             -> compiled as C11 standard (?)
# 	-Wall                -> enable common warnings (makes sense, still look into more)
#	-Wextra              -> enable even more warnings (makes sense, still look into more)
#	-Werror              -> treat every warning as an error so the build fails (very cool)
#	-g                   -> extra debug prints/info
#	-fsanitize=address   -> adds checks around mem access
#	-fsanitize=undefined -> reports undefined behavior at runtime
# LDFLAGS -> linker flags; used when compiled pieces are joined together in final program
# BUILD   -> place where compiled programs go, kind of a standard see that in Astera
#
# TODO: read up on these cflags more
	
CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined -Icommon -D_POSIX_C_SOURCE=200809L
LDFLAGS := -fsanitize=address,undefined
BUILD   := build

COMMON_SRC  := $(wildcard common/*.c)
HEADERS_H   := $(wildcard common/*.h)

DRILL_SRCS := $(wildcard drills/*.c)
DRILL_BINS := $(patsubst drills/%.c,$(BUILD)/%,$(DRILL_SRCS))

all: $(DRILL_BINS) $(BUILD)/regtool

$(BUILD)/%: drills/%.c $(COMMON_SRC) $(COMMON_H) | $(BUILD)
	$(CC) $(CFLAGS) $(filter %.c,$^) -o $@ $(LDFLAGS)
	
$(BUILD)/regtool: regdev/regtool.c regdev/regdev.c regdev/regdev.h regdev/regs.c regdev/regs.h $(COMMON_SRC) $(COMMON_H) | $(BUILD)
	$(CC) $(CFLAGS) $(filter %.c,$^) -o $@ $(LDFLAGS)

$(BUILD):
	mkdir -p $@

clean:
	rm -rf $(BUILD)