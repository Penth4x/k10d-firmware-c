ROOT    := ..
BUILD   := build

CC      := gcc
CFLAGS  := -O1 -g -Wall -Wextra -Werror -Wno-unused-parameter \
           -fsanitize=address,undefined -fno-omit-frame-pointer \
           -Ihost_include -idirafter $(ROOT)/cpu/include
LDFLAGS := -fsanitize=address,undefined

SUITES  := test_calendar_date test_fw_version test_gui_geometry test_ev_display_mapping test_runtime_lib_ops

FR30_TOOLCHAIN ?= /home/memorai/fr30-toolchain
FR30_CC        := $(FR30_TOOLCHAIN)/bin/fr30-elf-gcc
FR30_OBJCOPY   := $(FR30_TOOLCHAIN)/bin/fr30-elf-objcopy
# Single source of truth: derive target compiler flags directly from Makefile.gnu
# and compile against the REAL firmware headers (gnu-compat/include + cpu/include, no host_include).
FW_CFLAGS      := $(shell $(MAKE) --no-print-directory -C $(ROOT) -f Makefile.gnu print-cflags 2>/dev/null)
ifeq ($(filter -fno-ivopts,$(FW_CFLAGS)),)
$(error Failed to derive firmware CFLAGS from $(ROOT)/Makefile.gnu print-cflags (got: '$(FW_CFLAGS)'))
endif
FR30_CFLAGS    := $(FW_CFLAGS) -I$(ROOT)/gnu-compat/include -I$(ROOT)/cpu/include

FR30_SRCS := fr30/crt0.S fr30/test_fr30_main.c \
             $(ROOT)/gnu-compat/libgcc_shim.c \
             $(ROOT)/cpu/src/usb/usb_buf_util.c \
             $(ROOT)/cpu/src/common/runtime_lib_ops.c \
             $(ROOT)/cpu/src/common/calendar_date.c \
             $(ROOT)/cpu/src/hardware/fw_version.c \
             $(ROOT)/cpu/src/gui/gui_point.c \
             $(ROOT)/cpu/src/gui/gui_size.c \
             $(ROOT)/cpu/src/gui/gui_bounds.c

.PHONY: all host fr30 clean $(SUITES)

all: host fr30
	@echo "=== ALL HOST ASAN+UBSAN + FR30 BARE-METAL SUITES PASSED ==="

host: $(SUITES)
	@echo "=== ALL $(words $(SUITES)) HOST ASAN+UBSAN SUITES PASSED ==="

$(BUILD)/test_fr30.elf: $(FR30_SRCS) fr30/fr30_test.ld | $(BUILD)
	$(FR30_CC) $(FR30_CFLAGS) -T fr30/fr30_test.ld -nostdlib -Wl,--gc-sections $(FR30_SRCS) -o $@

$(BUILD)/test_fr30.bin: $(BUILD)/test_fr30.elf
	$(FR30_OBJCOPY) -O binary $< $@

fr30: $(BUILD)/test_fr30.bin
	python3 fr30/run_fr30_tests.py $(BUILD)/test_fr30.bin

$(BUILD):
	@mkdir -p $(BUILD)

$(BUILD)/test_calendar_date: test_calendar_date.c host_runtime.c $(ROOT)/cpu/src/common/calendar_date.c test_runner.h | $(BUILD)
	$(CC) $(CFLAGS) test_calendar_date.c host_runtime.c $(ROOT)/cpu/src/common/calendar_date.c -o $@ $(LDFLAGS)

$(BUILD)/test_fw_version: test_fw_version.c host_runtime.c $(ROOT)/cpu/src/hardware/fw_version.c test_runner.h | $(BUILD)
	$(CC) $(CFLAGS) test_fw_version.c host_runtime.c $(ROOT)/cpu/src/hardware/fw_version.c -o $@ $(LDFLAGS)

$(BUILD)/test_gui_geometry: test_gui_geometry.c host_runtime.c \
		$(ROOT)/cpu/src/gui/gui_point.c $(ROOT)/cpu/src/gui/gui_size.c $(ROOT)/cpu/src/gui/gui_bounds.c \
		test_runner.h | $(BUILD)
	$(CC) $(CFLAGS) test_gui_geometry.c host_runtime.c \
		$(ROOT)/cpu/src/gui/gui_point.c $(ROOT)/cpu/src/gui/gui_size.c $(ROOT)/cpu/src/gui/gui_bounds.c \
		-o $@ $(LDFLAGS)

$(BUILD)/test_ev_display_mapping: test_ev_display_mapping.c host_runtime.c $(ROOT)/cpu/src/common/ev_display_mapping.c test_runner.h | $(BUILD)
	$(CC) $(CFLAGS) -Wno-parentheses -Wno-implicit-fallthrough -Wno-sign-compare -Wno-int-to-pointer-cast \
		test_ev_display_mapping.c host_runtime.c $(ROOT)/cpu/src/common/ev_display_mapping.c -o $@ $(LDFLAGS)

$(BUILD)/test_runtime_lib_ops: test_runtime_lib_ops.c host_runtime.c $(ROOT)/cpu/src/common/runtime_lib_ops.c test_runner.h | $(BUILD)
	$(CC) $(CFLAGS) -Derrno=k10d_rt_errno -Wno-parentheses -Wno-sign-compare -Wno-pointer-to-int-cast -Wno-int-to-pointer-cast -Wno-unused-function -Wno-strict-aliasing \
		test_runtime_lib_ops.c host_runtime.c $(ROOT)/cpu/src/common/runtime_lib_ops.c -o $@ $(LDFLAGS)

$(SUITES): %: $(BUILD)/%
	./$(BUILD)/$@

clean:
	rm -rf $(BUILD)
