# i386 emulator

The purpose of this project is to make an i386 emulator on a fully custom virtual machine using software interpretation.

The [demo project](raylib_demo) uses Raylib and [KalaCLI](https://github.com/kalakit/kalacli) to run a VM that emulates the cpu. The emulator source code is in the [emulator](emulator) folder.

This is a `learning project` and is not meant for production use.

Currently the only target architecture is x86_64 and the target platforms are Windows 10+ and Linux distros supporting glibc 2.38 (Ubuntu 24.04/Fedora 39/Debian 13 etc).
