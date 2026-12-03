# i386 emulator

The purpose of this project is to make an Intel 80386DX 33 MHz CPU emulator on a fully custom virtual machine using software interpretation.

Currently the only target architecture is x86_64 and the target platforms are Windows 10+ and Linux distros supporting glibc 2.38 (Ubuntu 24.04/Fedora 39/Debian 13 etc).

This is a `learning project` and is not meant for production use.

## Repository structure

The emulator source code is in the [emulator](emulator) folder.

The [test kernel](test_kernel) folder contains a kernel for testing the capabilities of the emulator, it is not a real OS, it is used to ensure the emulator works like a real i386 CPU.

The [demo project](raylib_demo) uses Raylib and [KalaCLI](https://github.com/kalakit/kalacli) to run a VM that emulates the cpu.
