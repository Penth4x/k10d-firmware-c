# Makefile — K10D firmware via fr30-elf-gcc/as/ld (no Softune). Mode A packed-overlay.
# -Os (not -O2): GNU .text exceeded the 2MiB code budget (SYSTRAP@0x10a40000) by
# 6,223B; size-opt closes it. --gc-sections is FORBIDDEN here: it strips
# dispatch-table-reachable code and would ship a stock/GNU hybrid.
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
# in-place link (scripts/gen_inplace_gnu_lk.py): one section per function and per const object, so the linker can
# place each into the stock code holes (--enable-non-contiguous-regions)
INPLACE_CFLAGS ?= -ffunction-sections -fdata-sections
CFLAGS   = $(INPLACE_CFLAGS) -Os -Wa,-mrelax -std=gnu89 -ffreestanding -funsigned-char -fleading-underscore -fno-strict-aliasing -fno-delete-null-pointer-checks -fwrapv -fno-ivopts \
           -D'__interrupt=__attribute__((interrupt))' \
           -fno-aggressive-loop-optimizations \
           -Werror=implicit-function-declaration \
            -Werror=incompatible-pointer-types \
            -Wdiscarded-qualifiers -Werror=discarded-qualifiers \
            -Wignored-qualifiers -Werror=ignored-qualifiers \
           -Werror=int-conversion \
           -Werror=int-to-pointer-cast \
           -Werror=pointer-to-int-cast \
           -Werror=switch-outside-range \
           -Werror=overflow \
           -Werror=shift-count-overflow \
           -Werror=type-limits \
           -Werror=sign-compare \
           --param=min-pagesize=0 -Warray-bounds=2 -Werror=array-bounds -Werror=stringop-overflow \
           -Werror=compare-distinct-pointer-types \
           -Wcast-function-type -Werror=cast-function-type \
            -Wcast-qual -Werror=cast-qual \
            -Wduplicated-cond -Werror=duplicated-cond \
            -Wduplicated-branches -Werror=duplicated-branches \
            -Wlogical-op -Werror=logical-op \
            -Wmisleading-indentation -Werror=misleading-indentation \
            -Wnonnull -Werror=nonnull \
            -Waddress -Werror=address \
            -Wtautological-compare -Werror=tautological-compare \
            -Wbool-compare -Werror=bool-compare \
            -Wsequence-point -Werror=sequence-point \
            -Wunused-value -Werror=unused-value \
            -Wreturn-type -Werror=return-type \
            -Wuninitialized -Werror=uninitialized \
            -Wmaybe-uninitialized -Werror=maybe-uninitialized \
            -Wunused-but-set-variable -Werror=unused-but-set-variable \
            -Wimplicit-int -Werror=implicit-int \
            -Wdiv-by-zero -Werror=div-by-zero \
            -Wshift-negative-value -Werror=shift-negative-value \
            -Wshift-overflow=2 -Werror=shift-overflow \
            -Wsizeof-pointer-memaccess -Werror=sizeof-pointer-memaccess \
            -Wsizeof-array-argument -Werror=sizeof-array-argument \
            -Wsizeof-pointer-div -Werror=sizeof-pointer-div \
            -Wmemset-transposed-args -Werror=memset-transposed-args \
            -Wmemset-elt-size -Werror=memset-elt-size \
            -Wrestrict -Werror=restrict \
            -Wdangling-pointer -Werror=dangling-pointer \
            -Wnull-dereference -Werror=null-dereference \
            -Wclobbered -Werror=clobbered \
            -Wenum-compare -Werror=enum-compare \
            -Wenum-conversion -Werror=enum-conversion \
            -Woverride-init -Werror=override-init \
            -Wswitch-unreachable -Werror=switch-unreachable \
            -Wuse-after-free -Werror=use-after-free \
            -Winfinite-recursion -Werror=infinite-recursion \
            -Wempty-body -Werror=empty-body \
            -Wstring-compare -Werror=string-compare \
            -Wxor-used-as-pow -Werror=xor-used-as-pow \
            -Wint-in-bool-context -Werror=int-in-bool-context \
            -Wmultistatement-macros -Werror=multistatement-macros \
            -Wpacked-not-aligned -Werror=packed-not-aligned \
            -Winit-self -Werror=init-self \
            -Wunused-variable -Werror=unused-variable \
            -I gnu-compat/include -I cpu/include
GEN      = $(filter-out cpu/gen/lib911_thunks.asm,$(wildcard cpu/gen/*.asm))
# lib911_thunks.asm is Softune-only (.PROGRAM pseudo-op); the GNU build instead
# compiles the restored decompiled runtime (gnu-compat/runtime/) + C-name
# shims (gnu-compat/cnames.c) — GNU-side code only, no stock-address jumps.
CSRC    := $(shell find cpu/src -mindepth 2 -name '*.c' | sort)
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
# restored decompiled stock runtime (3583ef12^ bodies, GNU-lane only) + C-name
# shims for the funcs.h lib911 macros (gnu-compat/cnames.c)
RUNTIMESRC = $(wildcard gnu-compat/runtime/*.c)
RUNTIMEOBJ = $(patsubst gnu-compat/runtime/%.c,$(OUT)/runtime/%.o,$(RUNTIMESRC))
CNAMESOBJ  = $(OUT)/cnames.o
BRIDGEOBJ  = $(OUT)/softfloat_bridge.o
ALIASOBJ   = $(OUT)/runtime_aliases.o

.PHONY: all clean link inplace
all: $(OUT)/firmware_gnu.elf

$(SHIMOBJ): gnu-compat/libgcc_shim.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c -o $@ $<

$(LIBCOBJ): gnu-compat/libc_shim.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c -o $@ $<

$(OUT)/runtime/%.o: gnu-compat/runtime/%.c gnu-compat/runtime_decls.h
	@mkdir -p $(dir $@)
	# self-contained TU: runtime_decls.h replaces funcs.h/globals.h (the lib911
	# macros would rewrite these function names inside their own definitions)
	@$(CC) $(CFLAGS) -U__K10D_FUNCS_H__ -Dgnu_runtime_no_funcs -include gnu-compat/runtime_decls.h -ffunction-sections -c -o $@ $<

$(CNAMESOBJ): gnu-compat/cnames.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c -o $@ $<

$(BRIDGEOBJ): gnu-compat/softfloat_bridge.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -I gnu-compat -c -o $@ $<

$(ALIASOBJ): gnu-compat/runtime_aliases.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -I gnu-compat -c -o $@ $<

$(OUT)/firmware_gnu.elf: $(COBJS) $(GENOBJS) $(SHIMOBJ) $(RUNTIMEOBJ) $(CNAMESOBJ) $(BRIDGEOBJ) $(ALIASOBJ) $(OUT)/link.cmd $(OUT)/syms_linker.inc
	# LIBCOBJ (libc_shim.c: _strncpy) is NOT linked: the restored runtime body
	# (copy_string_with_limit.c etc.) + cnames.c shims cover the C names the
	# funcs.h macros need. No stock-address thunks: Andrew/Ferro veto — the GNU
	# candidate must not jump into stock bytes; runtime = GNU-side decompiled C.
	@echo "=== BUILD SUMMARY ==="
	@echo "C objects:   $(shell find $(COBJ) -name '*.o' ! -name '*.FAIL' 2>/dev/null | wc -l) / $(words $(CSRC))"
	@echo "Gen objects: $(shell find $(GENOBJ) -name '*.o' ! -name '*.FAIL' 2>/dev/null | wc -l) / $(words $(GEN))"
	@echo "C failures:  $(shell find $(COBJ) -name '*.FAIL' 2>/dev/null | wc -l)"
	@echo "Gen failures:$(shell find $(GENOBJ) -name '*.FAIL' 2>/dev/null | wc -l)"
	@echo "incompatible-pointer-types warnings: $(shell find $(COBJ) -name '*.err' -exec cat {} + 2>/dev/null | grep -c 'incompatible pointer type')"
	@echo "implicit-function-declaration warnings: $(shell find $(COBJ) -name '*.err' -exec cat {} + 2>/dev/null | grep -c 'implicit declaration')"
	@n=$$(find $(COBJ) $(GENOBJ) -name '*.FAIL' | wc -l); \
	if [ $$n -ne 0 ]; then echo "BUILD FAILED: $$((n)) object(s) did not compile; not linking"; rm -f $@; exit 1; fi
	@# Link all objects — use a RESPONSE FILE (too many for argv), listing only .o files matching current cpu/src/*/**/*.c and cpu/gen/*.asm so deleted/renamed .c files never leave stale .o in the link
	@python3 -c 'import pathlib; r=pathlib.Path("."); c=[str(pathlib.Path("$(COBJ)")/p.relative_to("cpu/src").with_suffix(".o")) for p in r.glob("cpu/src/*/**/*.c")]; g=[str(pathlib.Path("$(GENOBJ)")/p.with_suffix(".o").name) for p in r.glob("cpu/gen/*.asm") if p.name!="lib911_thunks.asm"]; pathlib.Path("$(OUT)/objects.lst.tmp").write_text("\n".join(sorted(c+g))+"\n")'
	@echo "$(SHIMOBJ)" >> $(OUT)/objects.lst.tmp; \
	for o in $(RUNTIMEOBJ) $(CNAMESOBJ) $(BRIDGEOBJ) $(ALIASOBJ); do echo "$$o" >> $(OUT)/objects.lst.tmp; done; \
	awk '!seen[$$0]++' $(OUT)/objects.lst.tmp > $(OUT)/objects.lst; \
	rm -f $(OUT)/objects.lst.tmp; \
	echo "LINKING $$(wc -l < $(OUT)/objects.lst) objects..." ; \
	{ cat $(OUT)/link.cmd; echo "@$(OUT)/objects.lst"; } > $(OUT)/ldfull.cmd; \
	$(LD) --relax @$(OUT)/ldfull.cmd -o $@ 2> $(OUT)/link.err; \
	rc=$$?; \
	if [ $$rc -ne 0 ]; then echo "LINK FAILED (rc=$$rc):"; head -15 $(OUT)/link.err; rm -f $@; exit $$rc; else \
	echo "Linked OK. Sections:"; $(OBJDUMP) -h $@ | grep -E "\.text|\.flasher|CRT0|ENTRY|SYSTRAP" | head -8; \
	fsz_hex=$$($(OBJDUMP) -h $@ | awk '$$2==".flasher"{print $$3}'); \
	if [ -n "$$fsz_hex" ]; then \
	  fsz=$$((0x$$fsz_hex)); \
	  if [ $$fsz -gt $$((0x15b4)) ]; then \
	    over=$$((fsz - 0x15b4)); \
	    echo "!!! gcc RAM flasher is $$over bytes over 0x15B4 (0x$$fsz_hex): overlaps its font, user_update is BROKEN on this image"; \
	  fi; \
	fi; fi

# Generate the ld command (section-start for every LOCATEd section + CODE base + entry)
# absolute data symbols for k10d-gnu.lk (INCLUDEd from gnu-out/), regenerated from the fcc build's .EQU maps
$(OUT)/syms_linker.inc: cpu/gen/syms.asm cpu/gen/named_data.asm scripts/gen_syms_linker.py
	@mkdir -p $(OUT)
	@python3 scripts/gen_syms_linker.py $@

$(OUT)/link.cmd: $(GEN) k10d-gnu.lk scripts/gen_link_cmd.py
	@mkdir -p $(OUT)
	@python3 scripts/gen_link_cmd.py $(CODEBASE) > $@
	@echo "link.cmd: $$(wc -l < $@) section-start args"

# C compile — record failures, don't halt (we want the full failure count).
# -MMD -MP -MF $@.d emits header dependencies so editing funcs.h or any class
# header automatically recompiles every affected .c TU (prevents stale .o
# masking -Werror=implicit-function-declaration or layout changes).
$(COBJ)/%.o: cpu/src/%.c
	@mkdir -p $(dir $@)
	@rm -f $@.FAIL
	@$(CC) $(CFLAGS) -MMD -MP -MF $@.d -c -o $@ $< 2> $@.err || { echo "COMPILE FAIL $<"; head -2 $@.err; rm -f $@ $@.d; touch $@.FAIL; }

# RAM flasher: rename .text -> .flasher (and .rodata* -> .flasher) so the
# linker script can pin it at 0x80000448 AT(0x10000200). gcc ignores fcc's
# #pragma section CODE=FLASHER, so we post-process the objects. One .text per object (no per-function sections),
# or the rename below has nothing to match.

$(COBJ)/000_ram_flasher/%.o: cpu/src/000_ram_flasher/%.c
	@mkdir -p $(dir $@)
	@rm -f $@.FAIL
	@$(CC) $(CFLAGS) -fno-function-sections -fno-data-sections -MMD -MP -MF $@.d -c -o $@ $< 2> $@.err || { echo "COMPILE FAIL $<"; head -2 $@.err; rm -f $@ $@.d; touch $@.FAIL; }
	@for s in .rodata .rodata.*; do \
	  $(OBJCOPY) --rename-section $$s=.flasher $@ 2>/dev/null || true; \
	done
	@$(OBJCOPY) --rename-section .text=.flasher $@

# Gen asm: convert FASM->gas, assemble (record failures too)
$(GENOBJ)/%.o: cpu/gen/%.asm scripts/fasm2gas.py
	@mkdir -p $(dir $@)
	@python3 scripts/fasm2gas.py $< $(dir $@)/$*.s
	@rm -f $@.FAIL
	@$(AS) -o $@ $(dir $@)/$*.s 2> $@.err || { echo "ASM FAIL $<"; head -2 $@.err; touch $@.FAIL; }

# In-place image: every function back in stock's own flash layout (no relocation), the cross-layer ABI at
# stock addresses (scripts/check_abi_pins.py must pass), stock's boot block kept. Output:
# $(OUT)/candidate_inplace.BIN + its ELF/map. Uses the relocated link of the same objects for its pins.
STOCK_BIN ?= /home/memorai/k10d-re/FWDC162B.BIN
inplace: $(OUT)/firmware_gnu.elf
	@n=$$(find $(COBJ) $(GENOBJ) -name '*.FAIL' | wc -l); \
	if [ $$n -ne 0 ]; then echo "BUILD FAILED: $$((n)) object(s) did not compile; no in-place image"; rm -f $(OUT)/candidate_inplace.BIN; exit 1; fi
	@python3 scripts/gen_inplace_gnu_lk.py --objdump $(OBJDUMP) --nm $(CROSS)nm --as $(AS) --objcopy $(OBJCOPY) \
	  $(OUT)/objects.lst $(OUT)/firmware_gnu.elf $(OUT)/link.cmd $(OUT)/inplace.lk $(OUT)/ip.cmd
	@$(LD) --relax @$(OUT)/ip.cmd -Map $(OUT)/ip.map -o $(OUT)/inplace.elf 2> $(OUT)/ip.err || { grep -v 'orphan section' $(OUT)/ip.err | head; exit 1; }
	@python3 scripts/check_abi_pins.py --nm $(CROSS)nm $(OUT)/inplace.elf
	@python3 scripts/check_flasher_stores.py --objdump $(OBJDUMP) --nm $(CROSS)nm --stock $(STOCK_BIN) $(OUT)/inplace.elf
	@FR30_TOOLCHAIN=$(FR30_TOOLCHAIN) python3 scripts/gnu_inplace_pack.py $(OUT)/inplace.elf $(STOCK_BIN) $(OUT)/inplace.lk $(OUT)/candidate_inplace.BIN
	@python3 scripts/elf_to_etr_map.py $(OUT)/inplace.elf $(OUT)/candidate_inplace.map

clean:
	rm -rf $(OUT)

check-self-add:
	@echo "Checking for GCC backend bug pattern (ldi negative-constant + self-add)..."
	@python3 scripts/check_self_add.py $(OUT)/firmware_gnu.elf

.PHONY: print-cflags
print-cflags:
	@printf '%s\n' "$(CFLAGS)"

# Include GCC -MMD -MP header dependency files for every C object (-MF $@.d -> <obj>.o.d).
DEPS := $(addsuffix .d,$(COBJS))
-include $(DEPS)
