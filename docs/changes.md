# openkal-platform: what each version changed

Newest first, as the README kept them before it was shortened; the README states the current release.

## What an image is observed and held by (0.23.0)

Every frame of an image is a link of the frame-pointer chain, which the
implementation's sampler and fault report walk (openkal 0.23); a frame with an
array or an address taken is guarded by a variable the C library sets from the
environment's randomness, since an image has no thread pointer to keep a guard
in; a local variable read before it is written reads zero; libc++ checks what
its fast mode checks; indirect branches land on marks and returns are checked
(CET on x86_64; pac-ret and BTI on aarch64) where the system enforces them, and
are no-ops where it does not. An image is named by its build-id, by which a
debugger finds what `okld debug-split` keeps apart.

0.23.1 names openkal-macos 0.21.3, whose answers to an initialiser that runs
before its own are the loader's record: a hosted program on macOS, whose C
library's initialiser reads its directories first, is given the directories it
was granted rather than the implementation's defaults (openkal-musl 0.27.1,
openkal-llvm-runtime 0.18.2 and openkal-image 0.4.2 are built over it).

0.23.2 names openkal-musl 0.27.2 and openkal-llvm-runtime 0.18.3. The C
library's image dependency selects openkal-ld 0.4.2, matching the loader in
this platform's version group. The earlier 0.23.1 archive remains unchanged.

0.23.3 names openkal-linux 0.24.1, openkal-musl 0.27.3,
openkal-llvm-runtime 0.18.4 and all four image packages at 0.4.3. The Linux
implementation and the native runner require Landlock ABI 3 before claiming
confinement of read-only grants; earlier ABIs cannot restrict file truncation.
The ABI probe cache uses atomic accesses during concurrent first queries.

These words reach every unit of the target, the std module included, from mcpp
2026.11.3.1 on, which this release requires (`[package] mcpp`): clang records
`-fcf-protection` in a module's BMI, and an earlier mcpp compiled the std module
without the platform's words, so every unit that imported it on x86_64 was
refused.

An image of this platform states its placement, so a runner places it at a base
of the boot and can make a snapshot of its initialisers, which openkal-musl and
openkal-llvm-runtime take part in (`checks/snapshot`; openkal-image
`docs/snapshot.md`). The pages a start executes first are a property of a
program's use, not of its build: the producer of an image that has measured them
(`okprof record --what touch`) writes them with `okld touch` before it signs or
publishes the image, and lays its code out by `okprof report --order` through
its own link flag (`--symbol-ordering-file`).

## A machine with no operating system, above RISC-V SBI (0.32.0)

`riscv64-none-musl` is a row this platform defines and serves: a program that
OpenSBI starts on a RISC-V machine, on the same C library and C++ run-time over
openkal-opensbi, so it is written in C or in C++23 with `import std`.

```toml
[target.riscv64-none-musl]
platform = "openkal-platform@0.32.0"
runner   = { enabled = true }
```

```sh
mcpp run --target riscv64-none-musl      # QEMU's virt with the OpenSBI it bundles; the status comes back
```

The row is the family's row with no system (`cfg(os = "none")`): what
openkal-musl and openkal-llvm-runtime state for a machine with no operating
system applies, among it the unwinder that finds its tables through the symbols
the linker script defines, since the program headers lie below the address the
firmware enters and are not loaded. openkal-opensbi supplies the entry, the
memory map (`board.ld`: the image at 0x80200000, a stack and a heap past it) and
the console. The machine description is the built-in `riscv64-none-elf` row's:
RV64GC, LP64D, the medium-any code model. A program's status leaves the machine
through the test finisher its device tree describes (openkal-opensbi 0.10.1);
SBI gives a program no arguments, and it receives none. The runner (xim's
`qemu-riscv`) boots a machine and is enabled by the project. An engine reads a
row a platform defines with no system from the release after mcpp 2026.11.22.1.

`checks/sbi` runs in CI: a C program allocates, reads the clock and ends with 7;
a C++ program sorts, throws across three frames with a destructor in each and
catches, and ends with 9.

## UEFI applications (0.28.0)

`x86_64-uefi` is a row this platform defines and serves (`[[platform.define]]`,
`[[platform.provider]] name = "uefi"`): an application the firmware loads, on
the same C library and C++ run-time over openkal-uefi, so it is written in C++23
with `import std`:

```toml
[target.x86_64-uefi]
platform = "openkal-platform@0.32.0"
runner   = { enabled = true }
```

The row is PE. mcpp 2026.11.13.1 realises the C environment by the container, as
for Windows, and ld.lld's MinGW driver (`link-emulation = "i386pep"`) links an
EFI application entered at `efi_main`. The provider states the row's own link,
layers and runner over `base = "none"`, so none of the ok images' conventions
reach it: `mcpp run` boots the application with dirun, xim's OVMF and its
profile (`{pkg:ovmf}/dirun.toml`) and QEMU, and `board/qemu-exit.S` returns the
status through QEMU's debug-exit port. A program that wants no C library states
`c-abi = false` for the row. Measured: `std::println` and `std::ranges::sort`, a
1.2 MB application, printed and returned 42 under OVMF in 0.8 s. The row and its
runner were openkal-uefi-platform 0.1.0, which is folded here and into
openkal-uefi's example.

An ok image runs on firmware as it runs on the other systems: the runner's
`hosts` include `uefi-x86_64`, so `mcpp pack --pkg-format single-file --systems
uefi-x86_64` builds the carrier for the row and places the image in its `.oke`
section, and the core runner (openkal-image 0.6.3) places the image through
`openkal.exec`. The board makes standard error the console (OVMF's `StdErr`
reaches no serial reader), and the machine has 2 GiB: memory is backed when the
allocator reserves it, and the carrier's allocator and the image's each place a
32 MiB arena at a 256 MiB alignment (openkal-musl 0.29.6, openkal-uefi 0.10.0).
Measured: an image that prints, writes to standard error, throws and catches,
carried by a 2.4 MB application, returned its status 7 under OVMF in 0.4 s.

## System V programs (0.30.0)

`i686-svr4-musl` is a row this platform defines and serves (`[[platform.provider]]
name = "svr4"`): a program of the i386 kernel interface of UNIX System V Release 4
and its descendants (UnixWare, Solaris x86, OpenServer), on the same C library
and C++ run-time over openkal-svr4, so it is written in C++23 with `import std`:

```toml
[target.i686-svr4-musl]
platform = "openkal-platform@0.32.0"
runner   = { enabled = true }
```

Nothing of a system is linked or read. A program is one static ELF32 executable
that enters the kernel through the call gate; openkal-svr4 issues the part of the
interface the systems share, and takes an older call or reports `not supported`
where one lacks a call. The system is this platform's statement
(`[[platform.system]] name = "svr4"`), and the implementation is the provider's
`kernel-abi` layer: openkal-musl names no implementation for the system. The
row's flags are the DOS row's (`-march=i486`, emulated thread-local storage,
unwind tables, the stack aligned to sixteen bytes), and the allocator is musl's
own.

The row has no threads (the kernel of Release 4.0 has none), no random source
and no network. From platform 0.31.0 it starts other programs: openkal-svr4 0.3.0
claims `openkal.process` and `openkal.space`, and the runner is ibcs-us 4.3-2, in
which a program that replaces its image stays in the emulation. Its tier is
`preview`.

`mcpp run` runs the program under xim's `ibcs-us`, on a Linux x86_64 host that
lets an unprivileged user make a user namespace. **That is an emulation of the
interface and not a System V kernel**: it shows that the program issues the calls
as the interface states them. Measured under it, as UnixWare 7, Solaris and
OpenServer 5: the specification's suite conforms in every observation made (111
held), and a C++23 program with `import std` sorted its arguments, caught an
exception, made, renamed, listed (301 names) and removed files, and returned 7,
unoptimised and optimised.

**On a System V kernel (0.30.1), measured once and not by CI.** AT&T UNIX System
V/386 Release 4.0 Version 3.0 was installed in QEMU from its floppy set, which this
platform neither holds nor distributes, on the developer's machine. The
specification's suite conformed there in every observation made (111 held), and the
program of `checks/svr4` and a C program ran, unoptimised and optimised, as they do
under the emulation. One difference was found and is the row's from 0.30.1: that
kernel kills an executable that has a `PT_PHDR` entry and no `PT_INTERP` one, which
a static link writes by default, so the row states its program headers
(`link/svr4.ld`: the same three segments, no `PT_PHDR`). The unoptimised
executables were stripped of their debugging sections to fit a floppy.

**openkal-svr4 0.3.0 (platform 0.31.0), measured by its CI.** The suite of openkal
0.26.0 with the features `env`, `time`, `fs`, `terminal`, `process` and `space`
holds 168 observations and fails none on the same System V kernel in QEMU (dirun
0.8.0 with xim's `svr4-disk-image`), and holds 157 and fails none under each of
ibcs-us 4.3-2's three interfaces.

## DOS programs (0.28.0; technical experiment only)

`i686-dos-musl` is a row this platform defines and serves (`[[platform.provider]]
name = "dos"`): a program a DPMI host runs, on the same C library and C++
run-time over openkal-dos, so it is written in C++23 with `import std`:

```toml
[target.i686-dos-musl]
platform = "openkal-platform@0.32.0"
```

The row is TECHNICAL EXPERIMENT ONLY (openkal-dos's README). A program is the
stub of openkal-dos followed by an ELF32 i386 executable linked at its address;
the seal `okdos` (openkal-dos-tools) writes the stub, and the stub enters 32-bit
protected mode through the machine's DPMI host or CWSDPMI beside the program. The
row's flags are its conventions: `-march=i486`, emulated thread-local storage
(there is no thread register the toolchain can address), unwind tables for
every unit, and the stack aligned to sixteen bytes at a call, as an i386 ok
image's is (the row's code calls images and is called by them). The provider's
link is `ld.lld -static --image-base=0x1000 -z norelro -z stack-size=1048576
--gc-sections --eh-frame-hdr`, entered at `okdos_entry`, over `base = "none"`, and
the platform's tools it carries are the one its seal names (mcpp 2026.11.13.1):
a DOS build builds `okdos` alone, and an ok image does not build it. `mcpp run`
runs the program with dirun and xim's DOSBox Staging profile, which places
CWSDPMI beside it. Measured: a C++23 program with `import std`, an exception
crossing a frame, `std::ranges::sort`, a sleep and `getenv` printed and returned
7 under DOSBox Staging. Through openkal-dos's `fs`, `std::filesystem` and
`std::fstream` work on the FAT volumes: a program wrote, appended, read, renamed,
listed, resized and removed files and directories there (measured). openkal-dos
provides `abort`, `env`, `exec`, `fs`, `memory`, `stream`, `terminal` and
`time`. `region` is absent, because the DPMI host CWSDPMI is DPMI 0.90.

The stack (0.29.1) is the executable's statement: the row links with `-z
stack-size=1048576`, and openkal-dos 0.1.1's stub reads PT_GNU_STACK's size and
places the stack above a guard page (DPMI `0507h`), so an overflow is a reported
page fault rather than a write over the program. A project states another size
with its own link flags. Measured: 64 frames of 8 KiB return under DOSBox
Staging.
