#!/usr/bin/env python3
import shutil
import subprocess
import sys
from pathlib import Path

VERSION = "v2026.12.6"
CLANG = "clang"
ROOT = Path(__file__).parent.resolve()
SRC_DIR = ROOT / "src"
DIST_DIR = ROOT / "dist"
BUILD_ROOT = ROOT / "build"
LINKER_SRC = ROOT / "linker.ld"

BASE_SRCS = [
    "src/startup.c",
    "src/board.c",
    "src/display.c",
    "src/font.c",
    "src/dmm.c",
    "src/dmm_text.c",
    "src/dmm_stats.c",
    "src/battery_calc.c",
    "src/hold_confirm.c",
    "src/ui_text.c",
    "src/ui_status.c",
    "src/scope_overlay.c",
    "src/settings.c",
    "src/fpga.c",
    "src/scope.c",
    "src/siggen.c",
    "src/fw_update.c",
    "src/screenshot.c",
    "src/w25q.c",
    "src/usb_msc.c",
    "src/bootloader.c",
    "src/ui.c",
    "src/main.c",
    "src/fft.c",
    "src/arb_csv.c",
    "src/gfx.c",
    "src/ui_fonts.c",
    "src/i18n.c",
    "src/fpga_clock.c",
    "src/scope_timebase.c",
]

TARGETS = [
    {
        "name": "lt-hw4-ring",
        "app_base": "0x08008000",
        "app_flash_size": "0x00038000",
        "fw_stage_base": "0x08040000",
        "hw40": "0",
        "legacy_ring_trigger": "1",
        "bitstream": "src/fpga_bitstream.c",
        "output_bin": f"F2C23T-{VERSION}-08008000.bin",
    },
    {
        "name": "hw4.0",
        "app_base": "0x08007000",
        "app_flash_size": "0x00079000",
        "fw_stage_base": "0x08080000",
        "hw40": "1",
        "legacy_ring_trigger": "0",
        "bitstream": "src/fpga_bitstream_hw4.c",
        "output_bin": f"F2C23T-{VERSION}-HW4.0-08007000.bin",
    },
]


def run_cmd(cmd, cwd=ROOT):
    proc = subprocess.run(cmd, cwd=cwd)
    if proc.returncode != 0:
        raise RuntimeError(f"Command failed with code {proc.returncode}: {' '.join(str(c) for c in cmd)}")


def build_target(cfg):
    target_name = cfg["name"]
    print(f"=== Building target: {target_name} ===")
    build_dir = BUILD_ROOT / target_name
    build_dir.mkdir(parents=True, exist_ok=True)

    app_base = cfg["app_base"]
    app_flash_size = cfg["app_flash_size"]
    fw_stage_base = cfg["fw_stage_base"]
    hw40 = cfg["hw40"]
    ring_trig = cfg["legacy_ring_trigger"]

    run_cmd([sys.executable, str(ROOT / "tools" / "check_layout.py"),
             "--layout-only", app_base, app_flash_size, fw_stage_base])

    # 1. Prepare linker script
    linker_script = build_dir / "linker.ld"
    linker_text = LINKER_SRC.read_text(encoding="utf-8")
    linker_text = linker_text.replace("ORIGIN = 0x08008000", f"ORIGIN = {app_base}")
    linker_text = linker_text.replace("LENGTH = 224K", f"LENGTH = {app_flash_size}")
    linker_script.write_text(linker_text, encoding="utf-8")

    # 2. Pack FPGA bitstream (and apply legacy ring trigger patch for lt-hw4)
    fpga_src = ROOT / cfg["bitstream"]
    if hw40 == "0" and ring_trig == "1":
        ring_bitstream = build_dir / "ring-bitstream.c"
        print("  GEN ring-bitstream.c")
        run_cmd([sys.executable, str(ROOT / "tools" / "fpga" / "legacy_trigger.py"), str(ring_bitstream)])
        fpga_src = ring_bitstream
    fpga_packed_c = build_dir / "fpga_packed.c"
    print(f"  PACK {fpga_src.name}")
    run_cmd([sys.executable, str(ROOT / "tools" / "fpga" / "pack.py"), str(fpga_src), str(fpga_packed_c)])

    # 3. Compile objects
    cflags = [
        "-target", "armv7em-none-eabi",
        "-mcpu=cortex-m4",
        "-mfpu=fpv4-sp-d16",
        "-mfloat-abi=softfp",
        "-mthumb",
        "-ffreestanding",
        "-fno-builtin",
        "-fdata-sections",
        "-ffunction-sections",
        "-fno-unwind-tables",
        "-fno-asynchronous-unwind-tables",
        "-Os",
        "-Wall",
        "-Wextra",
        "-Werror",
        "-I", str(SRC_DIR),
        f"-DAPP_BASE_ADDR={app_base}u",
        f"-DAPP_FLASH_SIZE_BYTES={app_flash_size}u",
        f"-DFW_STAGE_BASE_ADDR={fw_stage_base}u",
        f"-DHW_TARGET_HW40={hw40}",
        "-DDMM_UART_BAUD=9600",
        "-DFPGA_SPI_BR=2",
        "-DSCOPE_HW_CAPTURE=1",
        "-DSCOPE_UI_SAFE_STUB=0",
        "-DSCOPE_ANALOG_CONFIG=1",
        "-DSCOPE_ATTENUATOR_CONFIG=1",
        f'-DFIRMWARE_VERSION_TEXT="{VERSION}"',
    ]
    if hw40 == "0" and ring_trig == "1":
        cflags.append("-DLEGACY_RING_TRIGGER=1")

    objs = []
    for src in BASE_SRCS:
        src_path = ROOT / src
        obj_path = build_dir / (src_path.stem + ".o")
        objs.append(obj_path)
        print(f"  CC {src}")
        run_cmd([CLANG] + cflags + ["-c", str(src_path), "-o", str(obj_path)])

    fpga_packed_o = build_dir / "fpga_packed.o"
    objs.append(fpga_packed_o)
    print("  CC fpga_packed.c")
    run_cmd([CLANG] + cflags + ["-c", str(fpga_packed_c), "-o", str(fpga_packed_o)])

    # 4. Link ELF
    elf_path = build_dir / "f2c23t_hello.elf"
    map_path = build_dir / "f2c23t_hello.map"
    ldflags = [
        "-target", "armv7em-none-eabi",
        "-mcpu=cortex-m4",
        "-mfpu=fpv4-sp-d16",
        "-mfloat-abi=softfp",
        "-mthumb",
        "-nostdlib",
        "-fuse-ld=lld",
        f"-Wl,-T,{linker_script}",
        "-Wl,--gc-sections",
        f"-Wl,-Map,{map_path}",
    ]
    print(f"  LD {elf_path.name}")
    run_cmd([CLANG] + ldflags + [str(o) for o in objs] + ["-o", str(elf_path)])

    # 5. Convert to BIN and verify flash layout
    bin_path = build_dir / "f2c23t_hello.bin"
    print(f"  BIN {bin_path.name}")
    run_cmd([sys.executable, str(ROOT / "tools" / "elf2bin.py"), str(elf_path), str(bin_path), app_base])
    run_cmd([sys.executable, str(ROOT / "tools" / "check_layout.py"),
             str(bin_path), app_base, app_flash_size, fw_stage_base])

    # 6. Copy to dist
    DIST_DIR.mkdir(parents=True, exist_ok=True)
    out_bin = DIST_DIR / cfg["output_bin"]
    shutil.copy2(bin_path, out_bin)
    print(f"  -> Generated {out_bin} ({out_bin.stat().st_size:,} bytes)\n")


def main():
    if DIST_DIR.exists():
        shutil.rmtree(DIST_DIR)
    for target in TARGETS:
        build_target(target)
    print("All builds completed successfully!")


if __name__ == "__main__":
    main()
