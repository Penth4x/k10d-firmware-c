# Makefile — K10D firmware via fr30-elf-gcc/as/ld (no Softune). Mode A packed-overlay.
# Builds ALL cpu/src/*.c + cpu/gen/*.asm, links into gnu-out/firmware_gnu.elf.
# Outputs go to gnu-out/ (never touches cpu/out/ — the fcc build).

# Override with FR30_TOOLCHAIN=/path/to/prefix (make variable or environment).
FR30_TOOLCHAIN ?= /home/memorai/fr30-toolchain
export PATH := $(FR30_TOOLCHAIN)/bin:$(PATH)
# Full path when the toolchain is there (GNU make 3.81, as on macOS, ignores the exported PATH
# for directly executed commands); otherwise whatever is on PATH.
CROSS   = $(if $(wildcard $(FR30_TOOLCHAIN)/bin/fr30-elf-gcc),$(FR30_TOOLCHAIN)/bin/)fr30-elf-
CC      = $(CROSS)gcc
AS      = $(CROSS)as
LD      = $(CROSS)ld
OBJCOPY = $(CROSS)objcopy
OBJDUMP = $(CROSS)objdump

CODEBASE ?= 0x10840000
CFLAGS   = -O2 -std=gnu89 -ffreestanding -funsigned-char -fleading-underscore -fno-strict-aliasing -fno-delete-null-pointer-checks -fwrapv -fno-ivopts \
           -fno-aggressive-loop-optimizations \
           -Wno-implicit-function-declaration \
           -Wno-error=incompatible-pointer-types \
           -Wno-error=int-conversion \
           -Wno-error=int-to-pointer-cast \
           -Wno-error=pointer-to-int-cast \
           -Wno-error=switch-outside-range \
           -Wno-error=overflow \
           -Wno-error=shift-count-overflow \
           -Wno-error=compare-distinct-pointer-types \
           -I gnu-compat/include -I cpu/include
GEN      = $(wildcard cpu/gen/*.asm)
CSRC     = $(wildcard cpu/src/*/*.c)
OUT      = gnu-out
COBJ     = $(OUT)/obj
GENOBJ   = $(OUT)/genobj
CFLAGS_S = $(CFLAGS) -S

# C objects: one .o per .c
COBJS    = $(patsubst cpu/src/%.c,$(COBJ)/%.o,$(CSRC))
# Gen asm: convert to .s then assemble to .o
GENOBJS  = $(patsubst cpu/gen/%.asm,$(GENOBJ)/%.o,$(GEN))
# libgcc shim (divsi3/modsi3/frv_reg_unset) — this GCC mirror has no libgcc.a
SHIMOBJ  = $(OUT)/libgcc_shim.o
# libc shim (strncpy) — freestanding build, no libc
LIBCOBJ  = $(OUT)/libc_shim.o

.PHONY: all clean link
all: $(OUT)/firmware_gnu.elf

$(SHIMOBJ): gnu-compat/libgcc_shim.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c -o $@ $<

$(LIBCOBJ): gnu-compat/libc_shim.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c -o $@ $<

$(OUT)/firmware_gnu.elf: $(COBJS) $(GENOBJS) $(SHIMOBJ) $(LIBCOBJ) $(OUT)/link.cmd $(OUT)/syms_linker.inc
	@echo "=== BUILD SUMMARY ==="
	@echo "C objects:   $(shell find $(COBJ) -name '*.o' ! -name '*.FAIL' 2>/dev/null | wc -l) / $(words $(CSRC))"
	@echo "Gen objects: $(shell find $(GENOBJ) -name '*.o' ! -name '*.FAIL' 2>/dev/null | wc -l) / $(words $(GEN))"
	@echo "C failures:  $(shell find $(COBJ) -name '*.FAIL' 2>/dev/null | wc -l)"
	@echo "Gen failures:$(shell find $(GENOBJ) -name '*.FAIL' 2>/dev/null | wc -l)"
	@echo "incompatible-pointer-types warnings: $(shell cat $(COBJ)/*/*.err 2>/dev/null | grep -c 'incompatible pointer type')"
	@echo "implicit-function-declaration warnings: $(shell cat $(COBJ)/*/*.err 2>/dev/null | grep -c 'implicit declaration')"
	@n=$$(find $(COBJ) $(GENOBJ) -name '*.FAIL' | wc -l); \
	if [ $$n -ne 0 ]; then echo "BUILD FAILED: $$((n)) object(s) did not compile; not linking"; rm -f $@; exit 1; fi
	@# Link all objects — use a RESPONSE FILE (too many for argv)
	@find $(COBJ) $(GENOBJ) -name '*.o' ! -name '*.FAIL' 2>/dev/null | sort > $(OUT)/objects.lst; \
	echo "$(SHIMOBJ)" >> $(OUT)/objects.lst; \
	echo "$(LIBCOBJ)" >> $(OUT)/objects.lst; \
	echo "LINKING $$(wc -l < $(OUT)/objects.lst) objects..." ; \
	{ cat $(OUT)/link.cmd; echo "@$(OUT)/objects.lst"; } > $(OUT)/ldfull.cmd; \
	$(LD) @$(OUT)/ldfull.cmd -o $@ 2> $(OUT)/link.err; \
	rc=$$?; \
	if [ $$rc -ne 0 ]; then echo "LINK FAILED (rc=$$rc):"; head -15 $(OUT)/link.err; rm -f $@; exit $$rc; else \
	echo "Linked OK. Sections:"; $(OBJDUMP) -h $@ | grep -E "\.text|CRT0|ENTRY|SYSTRAP" | head -6; fi

# Generate the ld command (section-start for every LOCATEd section + CODE base + entry)
# absolute data symbols for k10d-gnu.lk (INCLUDEd from gnu-out/), regenerated from the fcc build's .EQU maps
$(OUT)/syms_linker.inc: cpu/gen/syms.asm cpu/gen/named_data.asm scripts/gen_syms_linker.py
	@mkdir -p $(OUT)
	@python3 scripts/gen_syms_linker.py $@

$(OUT)/link.cmd: $(GEN) k10d-gnu.lk scripts/gen_link_cmd.py
	@python3 scripts/gen_link_cmd.py $(CODEBASE) > $@
	@echo "link.cmd: $(shell wc -l < $@) section-start args"

# C compile — record failures, don't halt (we want the full failure count)
$(COBJ)/%.o: cpu/src/%.c
	@mkdir -p $(dir $@)
	@rm -f $@.FAIL
	@$(CC) $(CFLAGS) -c -o $@ $< 2> $@.err || { echo "COMPILE FAIL $<"; head -2 $@.err; touch $@.FAIL; }

# Gen asm: convert FASM->gas, assemble (record failures too)
$(GENOBJ)/%.o: cpu/gen/%.asm scripts/fasm2gas.py
	@mkdir -p $(dir $@)
	@python3 scripts/fasm2gas.py $< $(dir $@)/$*.s
	@rm -f $@.FAIL
	@$(AS) -o $@ $(dir $@)/$*.s 2> $@.err || { echo "ASM FAIL $<"; head -2 $@.err; touch $@.FAIL; }

clean:
	rm -rf $(OUT)

check-self-add:
	@echo "Checking for GCC backend bug pattern (ldi negative-constant + self-add)..."
	@python3 scripts/check_self_add.py $(OUT)/firmware_gnu.elf
