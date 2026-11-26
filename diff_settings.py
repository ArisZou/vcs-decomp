def apply(config, args):
    config["baseimg"] = "baserom/SLUS_215.90"
    config["myimg"] = "build/SLUS_215.90.elf"
    config["mapfile"] = "build/SLUS_215.90.map"
    config["source_directories"] = ["src", "include"]
    config["arch"] = "mipsel"
    config["objdump_executable"] = "tools/binutils/ee-objdump"
    config["make_command"] = ["make"]
    config["expected_dir"] = "expected/"
