# cpu/link.mk — relocatable link as a real dependency graph (replaces the hand-rolled bash).
#   make -f link.mk -jN        : per-unit .rel (relink only when an obj is newer) -> firmware.abs
#                                -> firmware.mhx -> candidate. No-change build does NOTHING.
# FLNK -r is concurrency-safe on a shared wine prefix (tested), so -jN needs no per-job prefix.
# Invoked by cpu/build.sh after the compile/assemble phases produce out/obj/*.obj.
.DEFAULT_GOAL := all
SHELL    := /bin/bash
SOFTUNE  ?= /home/memorai/k10d-re/softune
FW131    ?= /home/memorai/k10d-re/FWDC162B.BIN
CPU      := MB91F128
# set by cpu/build.sh (the ONE definition). The relocated CODE/CONST/SYSTRAP block goes PAST the end
# of the stock image (0x10840000): 0x10622400.. overlaps flash data blocks at 0x107d0000/0x107e0000
# and the companion-CPU image at 0x10800000, which the 2 MB packed block had grown into (d338).
CODEBASE ?= 0x10840000
HERE     := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))
OUT      := $(HERE)/out
OBJDIR   := $(OUT)/obj
RELDIR   := $(OUT)/rel
WP       := $(OUT)/wp_golden
export WINEPREFIX := $(WP)
export WINEDEBUG  := -all

# Z:\abs\path  (wine drive Z = filesystem root); matches build.sh w()
W = Z:$(subst /,\,$(abspath $1))
# FLNK with F9998 (intermittent wine file-open) retry; $1=optfile $2=target
define FLNK
	for t in 1 2 3 4; do rm -f $2; \
	  wine $(SOFTUNE)/BIN/FLNK911S.EXE -f "$(call W,$1)" > $2.log 2>&1; \
	  [ -s $2 ] && break; \
	  grep -qi F9998 $2.log && { sleep 2; continue; }; break; \
	done; \
	[ -s $2 ] || { echo "LINK FAIL $2:"; head -4 $2.log; exit 1; }
endef

include $(OUT)/units.mk

.PHONY: all
all: $(OUT)/candidate_FWDC162B.BIN

# one relocatable per unit; prereqs (its objs) come from units.mk
# The option file is written by make itself ($(file)), not by a shell loop over $^: make hands a recipe line
# to bash as ONE argument, and a unit of ~1,900 objects (126_companion_spi_driver after the vtable-stub
# recovery) exceeds the kernel's 128 KiB single-argument limit ("Argument list too long").
$(RELS):
	@mkdir -p $(RELDIR)
	$(file >$@.opt,-cpu $(CPU))
	$(file >>$@.opt,-r)
	$(file >>$@.opt,-Xm)
	$(file >>$@.opt,-o $(call W,$@))
	$(foreach o,$^,$(file >>$@.opt,Z:$(subst /,\,$(o))))
	@$(call FLNK,$@.opt,$@)

# absolute link of the unit relocatables -> firmware.abs (+ map). lib911's RAM sections go where stock linked
# them: INIT (initialised by stock's startup copy: __ptrfile, errno) and DATA (@__stream -- stock's startup writes
# its address 0x8005b2b4 into __ptrfile+8, which the library code reads).
# The RAM placements come BEFORE CODE: a section without its own -sc follows the last placed one, so with
# them after CODE the relocated CONST and SYSTRAP landed in RAM after DATA (and the image had no syscall traps).
# This makefile is a prerequisite: a change to the link options must relink (it is filtered out of the inputs).
$(OUT)/firmware.abs: $(RELS) $(HERE)/link.mk
	@{ echo "-cpu $(CPU)"; echo "-a"; echo "-e _reset_entry"; echo "-sc INIT=0x80014a60"; echo "-sc DATA=0x8005b2b4"; \
	   echo "-sc FLASHER=0x80000448"; echo "-sc @FLASHER=0x10000200"; echo "-sc CODE=$(CODEBASE)"; \
	   echo "-dt"; echo "-pw 1023"; \
	   echo "-m $(call W,$(OUT)/firmware.map)"; echo "-o $(call W,$@)"; \
	   for r in $(filter %.rel,$^); do echo "Z:$${r//\//\\}"; done; } > $(OUT)/link.opt
	@$(call FLNK,$(OUT)/link.opt,$@)
	@grep -qiE 'E[0-9]+L:|unresolved' $@.log && { echo "LINK ERRORS:"; grep -iE 'E[0-9]+L:' $@.log|head; exit 1; } || true
	@echo "   LINKED: $$(stat -c%s $@) bytes"

$(OUT)/firmware.mhx: $(OUT)/firmware.abs
	@wine $(SOFTUNE)/BIN/F2MS.EXE -o "$(call W,$@)" "$(call W,$<)" >/dev/null 2>&1
	@test -s $@

$(OUT)/candidate_FWDC162B.BIN: $(OUT)/firmware.mhx $(HERE)/../scripts/overlay_fr.py
	@python3 $(HERE)/../scripts/overlay_fr.py $(OUT)/firmware.mhx $(FW131) 0x100f0000 0x100f0000 $@
