import sys
import platform
import subprocess
import shutil
import tomllib
import logging
import re
import tempfile
import json
import shlex
from pathlib import Path
from dataclasses import dataclass
from typing import List

SCRIPT_DIR = Path(__file__).parent.resolve()
TOML_PATH = SCRIPT_DIR / "build.toml"

PLATFORM: str = ""

REQUIRED_SECTIONS = ["references", "windows", "linux"]

BOOT_ADDRESS = 0x7C00
BOOT_SIZE = 512
KERNEL_ADDRESS = BOOT_ADDRESS + BOOT_SIZE
CD_SECTOR_SIZE = 2048
MAX_BOOT_IMAGE_SIZE = 32 * 1024

logging.basicConfig(
    level=logging.INFO,
    format="%(asctime)s %(levelname)s: %(message)s",
    datefmt="%H:%M:%S")

@dataclass
class TargetTable:
    boot: str
    asm: List[str]
    c: List[str]
    cpp: List[str]
    headers: List[str]
    linker: str
    outputdir: str
    outputname: str

@dataclass
class ProjectInfo:
    windows_table: TargetTable
    linux_table: TargetTable

def fail(message: str):
    logging.error(message)
    sys.exit(1)

def action_verify() -> ProjectInfo:
    print("----------------------------------------", flush=True)
    print(f"[ VERIFYING TOML FILE '{TOML_PATH.name}' ]", flush=True)

    if not TOML_PATH.is_file():
        fail("Did not find toml file!")

    try:
        with open(TOML_PATH, "rb") as f:
            data = tomllib.load(f)
    except (OSError, tomllib.TOMLDecodeError) as e:
        fail(f"Couldn't load toml file! Reason: {e}")

    for section in REQUIRED_SECTIONS:
        if section not in data or not isinstance(data[section], dict):
            fail(f"Section '{section}' is missing or not a table!")

    ref_sec = data["references"]
    for k, v in ref_sec.items():
        if isinstance(v, (list, dict)) or v is None or (isinstance(v, str) and not v.strip()):
            fail(f"Field '{k}' in section 'references' must be a single non-empty value!")

    lookup = {k: str(v).strip() for k, v in ref_sec.items()}
    pattern = re.compile(r"\$\{([^}]+)\}")

    def resolve(s: str, section: str, field: str, chain=()) -> str:
        def repl(m):
            key = m.group(1).strip()
            if key not in lookup:
                fail(f"Unknown placeholder '${{{key}}}' in '{section}.{field}'!")
            if key in chain:
                fail(f"Circular reference '{key}' in '{section}.{field}'!")
            return resolve(lookup[key], section, field, (*chain, key))
        return pattern.sub(repl, s)

    def parse_table(name: str) -> TargetTable:
        sec = data[name]

        def read_string(field: str) -> str:
            value = sec.get(field)
            if not isinstance(value, str) or not value.strip():
                fail(f"Field '{field}' in '{name}' must be a single non-empty string!")
            result = resolve(value.strip(), name, field).strip()
            if not result:
                fail(f"Field '{field}' in '{name}' resolved to an empty string!")
            return result

        def read_list(field: str) -> List[str]:
            value = sec.get(field)
            if not isinstance(value, list):
                fail(f"Field '{field}' in '{name}' must be a list of strings!")
            result = []
            for item in value:
                if not isinstance(item, str) or not item.strip():
                    fail(f"Field '{field}' in '{name}' contains an invalid entry!")
                item = resolve(item.strip(), name, field).strip()
                if not item:
                    fail(f"Field '{field}' in '{name}' contains an empty entry!")
                result.append(item)
            return result

        table = TargetTable(
            boot=read_string("boot"),
            asm=read_list("asm"),
            c=read_list("c"),
            cpp=read_list("cpp"),
            headers=read_list("headers"),
            linker=read_string("linker"),
            outputdir=read_string("outputdir"),
            outputname=read_string("outputname"))

        if not table.asm:
            fail(f"Section '{name}' must contain at least one assembly source!")

        if (Path(table.outputname).name != table.outputname
            or "/" in table.outputname or "\\" in table.outputname
            or Path(table.outputname).suffix.lower() != ".iso"):
            fail(f"Field 'outputname' in '{name}' must be an ISO filename without a directory!")

        return table

    info = ProjectInfo(
        windows_table=parse_table("windows"),
        linux_table=parse_table("linux"))

    logging.info(f"Toml file '{TOML_PATH.name}' verification succeeded!")
    return info

def target_path(value: str) -> Path:
    return (SCRIPT_DIR / value).resolve()

def relative_path(value: Path) -> str:
    # Use project-relative paths where possible, like KalaMake.
    if value.is_relative_to(SCRIPT_DIR):
        return value.relative_to(SCRIPT_DIR).as_posix()

    return value.as_posix()

def command_string(args: List[str]) -> str:
    if PLATFORM == "windows":
        return subprocess.list2cmdline(args)

    return shlex.join(args)

def generate_compile_commands(commands: List[dict]):
    comp_comm = SCRIPT_DIR / "compile_commands.json"

    print("----------------------------------------", flush=True)
    print("[ GENERATING COMPILE COMMANDS ]", flush=True)

    logging.info(f"Starting to create compile commands file at '{comp_comm}'.")

    try:
        with open(comp_comm, "w", encoding="utf-8") as f:
            json.dump(commands, f, indent=4)
            f.write("\n")
    except OSError as e:
        fail(f"Failed to create compile_commands.json! Reason: {e}")

    logging.info("Finished generating compile_commands.json!")

def action_build(info: ProjectInfo):
    print("----------------------------------------", flush=True)
    print(f"[ BUILDING TARGET '{PLATFORM}' ]", flush=True)

    target = info.windows_table if PLATFORM == "windows" else info.linux_table

    boot_source = target_path(target.boot)
    linker = target_path(target.linker)
    asm_sources = [target_path(s) for s in target.asm]
    c_sources = [target_path(s) for s in target.c]
    cpp_sources = [target_path(s) for s in target.cpp]
    headers = [target_path(s) for s in target.headers]

    for source in [boot_source, linker, *asm_sources, *c_sources, *cpp_sources]:
        if not source.is_file():
            fail(f"Source file '{source}' was not found!")

    for header in headers:
        if not header.is_dir():
            fail(f"Include directory '{header}' was not found!")

    tools = ["nasm", "ld.lld", "llvm-objcopy", "xorriso"]
    if c_sources:
        tools.append("clang")
    if cpp_sources:
        tools.append("clang++")

    for tool in tools:
        if shutil.which(tool) is None:
            fail(f"Required build tool '{tool}' was not found in PATH!")

    outputdir = target_path(target.outputdir)
    outputdir.mkdir(parents=True, exist_ok=True)
    output = outputdir / target.outputname
    if output.resolve() in [boot_source, linker, *asm_sources, *c_sources, *cpp_sources, TOML_PATH]:
        fail("ISO output would overwrite a build input!")

    def run(args: List[str]):
        logging.info(command_string(args))
        subprocess.run(args, cwd=SCRIPT_DIR, check=True)

    with tempfile.TemporaryDirectory(prefix="kernel-", dir=outputdir) as temp:
        tempdir = Path(temp)
        iso_dir = tempdir / "iso"
        iso_dir.mkdir()

        boot_bin = tempdir / "boot.bin"
        kernel_elf = tempdir / "kernel.elf"
        kernel_bin = tempdir / "kernel.bin"
        boot_image = iso_dir / "boot.img"
        iso_output = tempdir / target.outputname

        nasm_headers = [arg for path in headers for arg in ("-I", str(path) + "/")]
        compiler_headers = ["-I" + relative_path(path) for path in headers]

        # The BIOS loads the boot image at 0x7C00.
        # The first 512 bytes are the bootloader, followed by the kernel at 0x7E00.
        run(["nasm", "-f", "bin", *nasm_headers, str(boot_source), "-o", str(boot_bin)])

        boot_data = boot_bin.read_bytes()
        if len(boot_data) != BOOT_SIZE or boot_data[-2:] != b"\x55\xAA":
            fail("Bootloader must be exactly 512 bytes and end with the 0xAA55 boot signature!")

        objects = []
        compile_commands = []
        common_flags = [
            "--target=i386-none-elf",
            "-march=i386",
            "-m32",
            "-ffreestanding",
            "-fno-builtin",
            "-fno-stack-protector",
            "-fno-pic",
            "-fno-pie",
            "-fno-unwind-tables",
            "-fno-asynchronous-unwind-tables",
            "-mno-mmx",
            "-mno-sse",
            "-mno-sse2",
            "-msoft-float",
            "-Os",
            *compiler_headers
        ]

        for language, sources in (("asm", asm_sources), ("c", c_sources), ("cpp", cpp_sources)):
            for index, source in enumerate(sources):
                obj = tempdir / f"{language}_{index}.o"
                if language == "asm":
                    args = ["nasm", "-f", "elf32", *nasm_headers, str(source), "-o", str(obj)]
                elif language == "c":
                    args = ["clang", *common_flags, "-std=c17", "-x", "c", "-c", relative_path(source), "-o", str(obj)]
                else:
                    args = ["clang++", *common_flags, "-std=c++20",
                         "-fno-exceptions", "-fno-rtti", "-fno-threadsafe-statics",
                         "-fno-use-cxa-atexit", "-x", "c++", "-c", relative_path(source), "-o", str(obj)]

                # Only C and C++ sources are needed by clangd.
                if language != "asm":
                    compile_commands.append({
                        "directory": str(SCRIPT_DIR),
                        "command": command_string(args),
                        "file": relative_path(source),
                        "output": str(obj)})

                run(args)
                objects.append(str(obj))

        run(["ld.lld", "-m", "elf_i386", "--no-undefined", "-T", str(linker),
             "-o", str(kernel_elf), *objects])

        run(["llvm-objcopy", "-O", "binary", str(kernel_elf), str(kernel_bin)])

        kernel_data = kernel_bin.read_bytes()
        if not kernel_data:
            fail("Compiled kernel was empty!")

        # Pad to a complete CD sector and tell El Torito to load the entire image.
        # This initial boot method deliberately fits below physical address 0x10000.
        image = boot_data + kernel_data
        padded_size = ((len(image) + CD_SECTOR_SIZE - 1) // CD_SECTOR_SIZE) * CD_SECTOR_SIZE
        if padded_size > MAX_BOOT_IMAGE_SIZE:
            fail(f"Boot image exceeds the initial {MAX_BOOT_IMAGE_SIZE}-byte loader limit!")

        boot_image.write_bytes(image.ljust(padded_size, b"\0"))

        run(["xorriso", "-as", "mkisofs",
             "-o", str(iso_output),
             "-b", "boot.img",
             "-c", "boot.cat",
             "-no-emul-boot",
             "-boot-load-size", str(padded_size // BOOT_SIZE),
             str(iso_dir)])

        if not iso_output.is_file() or iso_output.stat().st_size == 0:
            fail("ISO creation did not produce an output file!")

        # Publish only after every build step has succeeded.
        iso_output.replace(output)

    generate_compile_commands(compile_commands)

    logging.info(f"Target '{PLATFORM}' build succeeded! Output: '{output}'")

def main():
    global PLATFORM

    _system = platform.system().lower()
    if _system == "windows":
        PLATFORM = "windows"
    elif _system == "linux":
        PLATFORM = "linux"
    else:
        fail(f"Platform '{_system}' is unsupported!")

    info = action_verify()

    try:
        action_build(info)
    except subprocess.CalledProcessError as e:
        fail(f"Build command failed with exit code {e.returncode}!")
    except OSError as e:
        fail(f"Build failed! Reason: {e}")

if __name__ == "__main__":
    main()
