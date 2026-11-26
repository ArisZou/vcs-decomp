SECTIONS
{
    HIDDEN(__romPos = 0);
    _gp = 0x4D50F0;
    header_ROM_START = __romPos;
    header_VRAM = ADDR(.header);
    .header : AT(header_ROM_START) SUBALIGN(16)
    {
        FILL(0x00000000);
        header_DATA_START = .;
        build/asm/header.s.o(.data);
        header_DATA_END = .;
        header_DATA_SIZE = ABSOLUTE(header_DATA_END - header_DATA_START);
    }
    __romPos += SIZEOF(.header);
    header_ROM_END = __romPos;
    header_VRAM_END = .;

    main_ROM_START = __romPos;
    main_VRAM = ADDR(.main);
    .main 0x100000 : AT(main_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        main_TEXT_START = .;
        build/asm/main.s.o(.text);
        build/src/script_math.cpp.o(.text);
        build/asm/main_001009f8.s.o(.text);
        build/src/dummy_object.cpp.o(.text);
        build/src/starter.cpp.o(.text);
        build/asm/main_00102f18.s.o(.text);
        build/src/lobject.cpp.o(.text);
        build/asm/main_001aa090.s.o(.text);
        build/src/ltable.cpp.o(.text);
        build/asm/main_00243350.s.o(.text);
        build/src/lstring.cpp.o(.text);
        build/asm/main_002bf588.s.o(.text);
        build/src/ldo.cpp.o(.text);
        build/asm/main_00335298.s.o(.text);
        build/src/lmem.cpp.o(.text);
        build/asm/main_003907e0.s.o(.text);
        build/src/placeable.cpp.o(.text);
        build/src/dummy.cpp.o(.text);
        build/asm/main_003a6850.s.o(.text);
        build/src/lfunc.cpp.o(.text);
        build/asm/main_003a6cc8.s.o(.text);
        build/src/entity.cpp.o(.text);
        build/asm/main_003c2ed0.s.o(.text);
        main_TEXT_END = .;
        main_TEXT_SIZE = ABSOLUTE(main_TEXT_END - main_TEXT_START);
        main_DATA_START = .;
        build/asm/main.s.o(.data);
        build/src/script_math.cpp.o(.data);
        build/asm/main_001009f8.s.o(.data);
        build/src/dummy_object.cpp.o(.data);
        build/src/starter.cpp.o(.data);
        build/asm/main_00102f18.s.o(.data);
        build/src/lobject.cpp.o(.data);
        build/asm/main_001aa090.s.o(.data);
        build/src/ltable.cpp.o(.data);
        build/asm/main_00243350.s.o(.data);
        build/src/lstring.cpp.o(.data);
        build/asm/main_002bf588.s.o(.data);
        build/src/ldo.cpp.o(.data);
        build/asm/main_00335298.s.o(.data);
        build/src/lmem.cpp.o(.data);
        build/asm/main_003907e0.s.o(.data);
        build/src/placeable.cpp.o(.data);
        build/src/dummy.cpp.o(.data);
        build/asm/main_003a6850.s.o(.data);
        build/src/lfunc.cpp.o(.data);
        build/asm/main_003a6cc8.s.o(.data);
        build/src/entity.cpp.o(.data);
        build/asm/main_003c2ed0.s.o(.data);
        build/assets/vutext.bin.o(.data);
        build/asm/data/data.data.s.o(.data);
        build/assets/vudata.bin.o(.data);
        main_DATA_END = .;
        main_DATA_SIZE = ABSOLUTE(main_DATA_END - main_DATA_START);
        main_RODATA_START = .;
        build/asm/main.s.o(.rodata);
        build/src/script_math.cpp.o(.rodata);
        build/asm/main_001009f8.s.o(.rodata);
        build/src/dummy_object.cpp.o(.rodata);
        build/src/starter.cpp.o(.rodata);
        build/asm/main_00102f18.s.o(.rodata);
        build/src/lobject.cpp.o(.rodata);
        build/asm/main_001aa090.s.o(.rodata);
        build/src/ltable.cpp.o(.rodata);
        build/asm/main_00243350.s.o(.rodata);
        build/src/lstring.cpp.o(.rodata);
        build/asm/main_002bf588.s.o(.rodata);
        build/src/ldo.cpp.o(.rodata);
        build/asm/main_00335298.s.o(.rodata);
        build/src/lmem.cpp.o(.rodata);
        build/asm/main_003907e0.s.o(.rodata);
        build/src/placeable.cpp.o(.rodata);
        build/src/dummy.cpp.o(.rodata);
        build/asm/main_003a6850.s.o(.rodata);
        build/src/lfunc.cpp.o(.rodata);
        build/asm/main_003a6cc8.s.o(.rodata);
        build/src/entity.cpp.o(.rodata);
        build/asm/main_003c2ed0.s.o(.rodata);
        build/asm/data/rodata.rodata.s.o(.rodata);
        main_RODATA_END = .;
        main_RODATA_SIZE = ABSOLUTE(main_RODATA_END - main_RODATA_START);
    }
    main_bss_VRAM = ADDR(.main_bss);
    .main_bss 0x004CD100 (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        main_SBSS_START = .;
        build/asm/data/sbss.sbss.s.o(.sbss);
        main_SBSS_END = .;
        main_SBSS_SIZE = ABSOLUTE(main_SBSS_END - main_SBSS_START);
        . = 0x004CD700 - 0x004CD100;
        main_BSS_START = .;
        build/asm/main.s.o(.bss);
        build/src/script_math.cpp.o(.bss);
        build/asm/main_001009f8.s.o(.bss);
        build/src/dummy_object.cpp.o(.bss);
        build/src/starter.cpp.o(.bss);
        build/asm/main_00102f18.s.o(.bss);
        build/src/lobject.cpp.o(.bss);
        build/asm/main_001aa090.s.o(.bss);
        build/src/ltable.cpp.o(.bss);
        build/asm/main_00243350.s.o(.bss);
        build/src/lstring.cpp.o(.bss);
        build/asm/main_002bf588.s.o(.bss);
        build/src/ldo.cpp.o(.bss);
        build/asm/main_00335298.s.o(.bss);
        build/src/lmem.cpp.o(.bss);
        build/asm/main_003907e0.s.o(.bss);
        build/src/placeable.cpp.o(.bss);
        build/src/dummy.cpp.o(.bss);
        build/asm/main_003a6850.s.o(.bss);
        build/src/lfunc.cpp.o(.bss);
        build/asm/main_003a6cc8.s.o(.bss);
        build/src/entity.cpp.o(.bss);
        build/asm/main_003c2ed0.s.o(.bss);
        build/asm/data/bss.bss.s.o(.bss);
        main_BSS_END = .;
        main_BSS_SIZE = ABSOLUTE(main_BSS_END - main_BSS_START);
    }
    __romPos += SIZEOF(.main);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 16);
    main_ROM_END = __romPos;
    main_VRAM_END = .;

    /DISCARD/ :
    {
        *(*);
    }
}
