AS      := tools/binutils/ee-as
LD      := tools/binutils/ee-ld
OBJCOPY := tools/binutils/ee-objcopy
CXX     := wibo tools/compiler/ee-gcc2.95.3/bin/ee-gcc.exe

ASFLAGS  := -EL -march=r5900 -mabi=eabi -Iinclude
CXXFLAGS := -x c++ -O2 -G0 -fno-exceptions -fno-rtti -fopt-stack -Iinclude
ifeq ($(NON_MATCHING),1)
CXXFLAGS += -DNON_MATCHING
endif

build/src/ltable.cpp.o: CXXFLAGS += -ffast-math
build/src/stats.cpp.o: CXXFLAGS += -ffast-math
build/src/clouds.cpp.o: CXXFLAGS += -ffast-math
LDFLAGS  := -EL -m elf32lr5900 --no-warn-mismatch -T SLUS_215.90.ld -T undefined_syms_auto.txt -T undefined_syms.txt -Map build/SLUS_215.90.map

ASM_SRCS := $(wildcard asm/*.s asm/data/*.s)
BIN_SRCS := $(wildcard assets/*.bin)
CPP_SRCS := $(wildcard src/*.cpp)
CPP_OBJS := $(CPP_SRCS:%.cpp=build/%.cpp.o)
CPP_DEPS := $(CPP_OBJS:%=%.d)
OBJS     := $(ASM_SRCS:%.s=build/%.s.o) $(BIN_SRCS:%.bin=build/%.bin.o) $(CPP_OBJS)

all: build/SLUS_215.90.elf
	@echo "Build complete."

.PHONY: all split check

split:
	.venv/bin/splat split splat.yaml
	python3 tools/fix_ld.py

check: build/SLUS_215.90.elf
	$(OBJCOPY) -O binary build/SLUS_215.90.elf build/SLUS_215.90.bin
	dd if=baserom/SLUS_215.90 bs=1 skip=4096 count=3985576 status=none of=build/baserom.bin
	cmp -l build/baserom.bin build/SLUS_215.90.bin | awk 'NR<=20{print} END{if(NR>0){if(NR>20) printf "... (%d total differing bytes)\n", NR; exit 1}}'
	sha1sum build/SLUS_215.90.bin

build/%.s.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) $< -o $@

build/%.bin.o: %.bin
	@mkdir -p $(dir $@)
	$(LD) -EL -m elf32lr5900 -r -b binary $< -o $@

build/%.cpp.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -Wp,-MD,$@.d -S $< -o $@.s
	@sed -i -e 's/\r//g' -e '1s|^[^:]*:|$@:|' $@.d
	python3 tools/fix_ee_s.py $@.s
	$(AS) $(ASFLAGS) -G0 $@.s -o $@

-include $(CPP_DEPS)

build/SLUS_215.90.elf: $(OBJS) SLUS_215.90.ld
	$(LD) $(LDFLAGS) $(OBJS) -o $@
