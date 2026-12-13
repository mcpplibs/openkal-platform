# openkal-platform: design notes

How this package is built and why: the details the README points to.

## What the platform states

| Group | Value |
|---|---|
| targets | `x86_64-openkal`, `aarch64-openkal`, `i686-openkal` (0.28.0) |
| toolchain | `llvm@23.1.3` |
| layers | `c-abi` openkal-musl (`posix`), `c++-abi` and `compiler-runtime` openkal-llvm-runtime |
| tools | `okld`, `okrun`, `okprof` (openkal-tools); `okdos` (openkal-dos-tools), the seal of the DOS row (0.28.0) |
| build | `-fPIC -femulated-tls -fvisibility=hidden -fasynchronous-unwind-tables`, stack-clash protection, `-ffunction-sections -fdata-sections`; frame pointers, `-fstack-protector-strong -mstack-protector-guard=global`, `-ftrivial-auto-var-init=zero`, libc++'s fast hardening (0.23.0); on x86_64 `-fcf-protection=full`; on aarch64 `-ffixed-x18 -mno-outline-atomics -mbranch-protection=pac-ret+bti` (not `standard`, which clang 23 counts the guarded control stack in) |
| link | `ld.lld`, entry `ok_main`, 64 KiB pages, relative relocations packed, `--gc-sections --icf=safe`, `--build-id=sha1`, retained debug relocations (0.24.0), the image notes produced by `okld note-source` |
| seal | the selected LLVM toolchain's `llvm-objcopy` prunes ordinary static relocations (0.24.0); `okld note`; `okld place`, the writable segments computed for the base the image's bytes choose (openkal 0.23); then `okld check --with` the shared images the program needs |
| naming | `{name}.oke`, `lib{name}.okso` |
| runner | `okrun {}`, on a machine of the image's architecture; `hosts` the systems and architectures okrun is built for, where a package that needs it can run |
| runner `debuggee` | `okrun --debugger {}` for a host debugger (0.24.0) |
| carrier | openkal-run, section `.oke`, entry `carrier/main.cpp`: with nothing carried the runner of a package, with an image or a zip of images the program that runs them from memory |
| plugin | `build.mcpp` provides the `okb` package format through `okld bundle --package` and selects the toolchain program used by the image seal |
| hosted | the toolchain and the layers for the host triples, over the system's openkal implementation |
| versions | the release group of the openkal family |

Platform 0.23.6 also sets emulated TLS for the linker's LTO code generation.
Compiling bitcode with `-femulated-tls` alone does not retain that choice at the
final link. Both ordinary object files and ThinLTO builds use the platform's
emulated thread-local storage.

Platform 0.24.0 selects openkal-musl 0.28.0, openkal-llvm-runtime 0.19.0
and image bindings 0.5.0 over the OpenKal 0.24 implementations.
The C library calls the optional resolved-name operation directly, preserving
its fallback, error and output-bound checks.

Platform 0.24.1 corrects that group: openkal-musl 0.28.1 keeps a directory's
whole name however long, openkal-llvm-runtime 0.19.1 reads a name beneath a
Windows volume as absolute, openkal-macos 0.22.1 sizes its confinement rules to
the grants of each start, and openkal-image 0.5.1 builds okrun over it.

Platform 0.24.2 changes one member: openkal-llvm-runtime 0.19.2 keeps the volume
of a name it rebuilds part by part (`lexically_normal`, `weakly_canonical`, and
`D:/a` / `/b`), which 0.19.1 lost on Windows, so that a launcher over the hosted
arrangement could not start its runner (openkal-llvm-runtime#68). It is the first
group released as a leaf and a patch of this group, through one index change.

Platform 0.24.3 changes one member: openkal-image 0.5.2, whose okrun.exe reserves
8 MiB + 256 KiB for the image's main thread, a thread's stack under
openkal-windows, where the linker's default was 1 MiB (an image recursing deeply
on its main thread, clangd.okb with `--sync` over the MSVC headers, overflowed
it on Windows; openkal-image#32).

Platform 0.24.4 changes one member: openkal-image 0.5.3, whose runner enters an
image in its convention's floating-point state (openkal SPEC 12.2): the x87 at
extended precision and MXCSR 0x1F80 on x86-64, FPCR zero on AArch64. A thread of
Windows begins with the x87 at double precision, under which openkal-musl's
`strtod("0.4")` read `0x1.99999999998p-2` (openkal-image#33).

Platform 0.24.5 changes one member: openkal-image 0.5.4, whose runner states
its openkal implementation as a capability (`mcpp:kernel-abi=openkal`) with a
default per system: an implementation the graph already has is the one bound,
and a system a platform defines needs no patch of openkal-run. The platform
requires mcpp 2026.11.9.1, which reads `[defaults]`.

Platform 0.25.0 is the openkal 0.25 family: openkal 0.25.0 (a second name for a
file, `kal_fs_hard_link`; the requests to end counted), openkal-linux 0.26.0,
openkal-macos 0.23.0, openkal-windows 0.21.0, openkal-musl 0.29.0, which finds a
program by the search rules of the system `kal_env_system` names and implements
`link` over `kal_fs_hard_link`, openkal-llvm-runtime 0.20.0 above it, and
openkal-image 0.5.5, built against the same family. The platform requires mcpp
2026.11.9.1, as 0.24.5 does.

Platform 0.26.0 adds FreeBSD and the interface-bound runner. Its hosted
arrangement serves `x86_64-freebsd-musl` and `aarch64-freebsd-musl`: openkal-musl
0.29.2 over openkal-freebsd 0.1.0 in its standalone arrangement, with
openkal-llvm-runtime 0.20.1 above it, as one static program with no C library of
the system beneath. openkal-image 0.6.1 binds only the interfaces its
implementation provides, and its okrun is built for FreeBSD as well, so
`freebsd-x86_64` and `freebsd-aarch64` are hosts of the runner. The platform
requires mcpp 2026.11.10.1; mcpp 2026.11.10.2 and later select it for the
FreeBSD musl rows by default.

Platform 0.27.0 states the identity its runner is built as on FreeBSD
(`runner.built-as`): `x86_64-freebsd-musl` and `aarch64-freebsd-musl`. mcpp
2026.11.12.1 reads the statement, and a package that carries its runner for
every system (`mcpp pack --mode self-contained --systems all`) carries
FreeBSD's; before, which identity a system's runner is was a table of the
engine. The version group is that of 0.26.0. An mcpp earlier than 2026.11.12.1
names the key it does not read and ignores it.

Platform 0.27.1 is a patch of the group. The implementations retire a handle
before closing it: openkal-linux 0.26.1, openkal-macos 0.23.1 and
openkal-windows 0.21.1. A connection, a listener and a datagram socket were
closed first, so a file another thread opened at that moment was left with a
stale handle, and above openkal-musl its reads and writes reached descriptor 0
(openkal-linux#53). openkal-musl 0.29.4 delivers the byte a `poll` held together
with what else has arrived from `recv`, `recvfrom` and `recvmsg`, as `read`
does; before, a program that polls before each `recv` took a stream one byte
per call (openkal-musl#52). The group stays on openkal-windows 0.21, the line
openkal-run and mcpplibs.os name. The platform's statements are those of 0.27.0.

Platform 0.28.0 adds Linux's thirty-two bit row, `i686-linux-musl`, to the hosted
arrangement (openkal 0.25.1, clause 5.5): openkal-musl 0.29.5 over openkal-linux
0.26.3's i386 system-call layer, with openkal-llvm-runtime 0.20.2 above it. A
Linux x86_64 machine runs its programs itself; CI builds and runs a hosted
program there and the specification's conformance suite through the platform.
The group follows openkal 0.25.3, whose conformance suite keeps the surface under
a link that discards what nothing reaches, and its implementations declare the
specification by its minor version (openkal-macos 0.23.3, openkal-windows 0.21.2,
openkal-freebsd 0.1.2; openkal-image 0.6.2), so a project that names any patch of
openkal 0.25 resolves with them.

Platform 0.28.0 also serves the ok image of the thirty-two bit class,
`i686-openkal` (openkal 0.25.1, clauses 5.5 and 12.2; openkal-image 0.6.3 reads,
checks, places, loads and debugs it). Its conventions are the ok images' own,
and three apply to every architecture or to i386 alone:
- `-z rela`: an image states its addends, which is i386's one difference from
  its linker's default.
- `-march=i486`: the 486's instructions, the least machine an i386 image runs
  on. DOSBox Staging 0.83, which runs the DOS row and its carrier, executes
  RDTSC and not CMPXCHG8B under every `cputype` (measured), so a sixty-four bit
  atomic is compiler-rt's call rather than the Pentium's instruction.
- `-mstack-alignment=16`: the System V i386 convention's sixteen bytes at a call
  (SPEC 12.2). The image's triple names no system, and for such a triple clang
  keeps four. Measured: okrun's own code, built for Linux, faulted on a `movaps`
  when an image built at four called it.

An i386 image runs on an i386 runner (`i686-linux-musl` on Linux), never inside
a runner of another architecture. mcpp registers the row `planned`; this
platform lists it among its targets with its toolchain, which serves it (mcpp
2026.11.14.1+), so a project names only the platform, and `--target openkal`
builds the three architectures:

```toml
[target.i686-openkal]
platform = "openkal-platform@0.33.0"
```

Measured: a C++23 image with `import std` and an exception across a frame,
built so, runs under an okrun built for `i686-linux-musl` on x86_64 Linux and
returns its status, unoptimised and optimised.

The same image runs on DOS (technical experiment only): the runner's `hosts`
include `dos-i686`, so `mcpp pack --pkg-format single-file --systems dos-i686`
builds openkal-run's core runner as a program of the DOS row below, with the
image in its `.oke` section. Measured under DOSBox Staging: the image sorted its
arguments, caught its exception, read DOS's `PATH` and returned 7.

Platform 0.33.0 is the openkal 0.27 family: openkal 0.27.1 (one release `kal_close`, one
interface-properties enquiry `kal_props`, one stream view `kal_stream_of`, the connection
interface `openkal.conn`, a file with no name, `openkal.buildinfo`, and `openkal.event`, many
sources in one wait), openkal-linux 0.28.1 (epoll), openkal-macos 0.25.1 and openkal-freebsd
0.3.1 (kqueue), openkal-windows 0.24.1 (a completion port), openkal-uefi 0.14.0,
openkal-dos 0.4.0 (openkal-dos-tools 0.3.0 unchanged), openkal-svr4 0.4.0 and openkal-opensbi
0.11.0; openkal-musl 0.31.0 and openkal-llvm-runtime 0.22.0 above them;
openkal-image 0.8.0, whose runner binds the 0.27 names (`kal_event_wait` as a call that waits).
The family is published once, at openkal 0.27.1: the 0.27.0 releases keep their tags and are not
in the index. The build program links mcpp.plugins
0.29.0 and mcpplibs.os 0.4.14. The platform requires mcpp 2026.12.13.1, which openkal 0.27's
build program needs (`import mcpp;`, `observes`).

Platform 0.32.0 is a minor release of the group. A program of the firmware and
of DOS starts programs: openkal-uefi 0.13.0 provides `openkal.process` through
`LoadImage` and `StartImage`, and openkal-dos and openkal-dos-tools 0.3.0
through EXEC, each a started program run to its end before the start returns
(openkal clause 7.19), so `x86_64-uefi` and `i686-dos-musl` state the interface
and a program's `posix_spawn` and `waitpid` start and wait for a program there.
openkal-musl 0.30.1 names them. openkal-windows 0.23.1: a program without
memory for its arguments and variables ends with that reason. `checks/uefi` and
`checks/dos` start themselves through the rows' runners in CI and read the
status 3. A row is added for a machine with no operating system above RISC-V SBI
firmware, `riscv64-none-musl` (below), with openkal-opensbi 0.10.1 joining the
group. It holds 0.31.3's member, openkal-image 0.7.3.

Platform 0.32.1 is a patch of the group with openkal-linux 0.27.2, which adds
riscv64 and reads a frame chain where `process_vm_readv` is absent. It adds the
row `riscv64-linux-musl` to the hosted arrangement: openkal-musl 0.30.3 over
openkal-linux's riscv64 system-call layer, with openkal-llvm-runtime 0.21.0 above
it. What the conformance suite measured under the translator is in the two
members. openkal-musl defines `__riscv_flush_icache`, the call the compiler makes
for `__builtin___clear_cache` on riscv64 Linux, and `__tls_get_addr` from the
thread pointer, the call riscv64's static link keeps for a general-dynamic access.
openkal-linux gives the riscv64 record of a signal's action the 32 bytes the
translator writes, and reads an ended program's record only where it was written.
A provider entry states the row's runner, qemu's user-mode translator
(`xim:qemu-user-riscv64`) on Linux x86_64, which runs without being enabled. CI
builds and runs a hosted program there and the specification's conformance suite
through the platform.

Platform 0.32.6 is a patch of the group: the openkal 0.26.4 family. openkal
0.26.4 adds a mode position of the stream a program writes, `KAL_TERM_PASS_OUTPUT`:
what is written reaches the display as written, a line feed not made a carriage
return and a line feed --- which a program that relays another terminal needs.
openkal-linux 0.27.6 and openkal-macos 0.24.5 answer it with the kernel's output
processing (`OPOST`) off; openkal-windows 0.23.6 with `DISABLE_NEWLINE_AUTO_RETURN`
while the console interprets sequences. A position is what a patch may add: the
group's other implementations, of 0.26.3 or earlier, read it as clear and conform
(openkal clause 8), and the image's runner forwards the mode word unchanged.

Platform 0.32.5 is a patch of the group: the openkal 0.26.3 family and
openkal-image 0.7.7. openkal 0.26.3 adds the optional interface `openkal.channel`
(a pair of endpoints whose messages carry bytes and handles, an end reaching a
started program where a stream goes, and a channel reached by a name in a
directory), `KAL_PROCESS_PROP_UNIT_HELD`, a unit in the terminal's foreground and a
start without a controlling terminal: openkal-linux 0.27.5 (`SOCK_SEQPACKET` and
`SCM_RIGHTS`), openkal-macos 0.24.4 (local stream sockets with framing of its own)
and openkal-windows 0.23.5 (message-mode pipes, a handle taken out of the sender;
it claims `UNIT_HELD`). okrun 0.7.7 binds the channel where the implementation
provides it, so an image built for this platform imports it, weakly or not, and
the runner and the carrier this group builds have it. The implementations of this
group that are of 0.26.2 (openkal-freebsd 0.2.0, openkal-dos 0.3.0) provide
openkal.process without `kal_process_job_foreground`, which 0.26.3 added to it, and
conform (openkal clause 8): okrun 0.7.7 binds an operation a patch added where the
implementation defines it and answers it `kal_err_not_supported` where it does
not, so the runner for FreeBSD and the DOS carrier link (0.7.6 did not).

Platform 0.32.4 is a patch of the group with one member, openkal-windows 0.23.4. A
C library above openkal reads the name servers from `/etc/resolv.conf`, the hosts
table from `/etc/hosts` and the roots from a bundle under `/etc/ssl`, and Windows
keeps none of them there: a program of this platform on Windows sent every name to
127.0.0.1 and found no root, so it reached no host where the same program reached
every host on Linux and macOS (mcpplibs/openkal#73). openkal-windows 0.23.4
supplies `/etc` among the preopens, `%LOCALAPPDATA%\openkal\etc`, written from the
system's name servers, hosts table and trust roots; the runner and the carrier this
group builds on Windows read it, and okrun 0.7.5's binaries are built over this
group. `checks/names` resolves a name and `localhost` through the C library and
reads a bundle of roots, on all four machines.

Platform 0.32.3 is a patch of the group with one member, openkal-musl 0.30.6:
a program of the hosted arrangement on macOS exports nothing. The loader
coalesces weak definitions across images by name, so the program's C++
`operator new` had become the one a system framework called; Security.framework,
which openkal-macos loads for `openkal.secret`, allocated through it on a
dispatch worker, into the C library's `malloc` on a thread the C library never
started, and the program ended. A program of 0.32.2 on macOS that reaches the
keychain (okrun 0.7.4 built over it among them) ends that way; this group's does
not. The hosted check on macOS asserts the program exports nothing.

Platform 0.32.2 is a patch of the group: the openkal 0.26.1 and 0.26.2 family,
openkal-image 0.7.4 and openkal-musl 0.30.5. openkal 0.26.2 adds the optional
interface `openkal.secret`, a secret the environment keeps for the user the
program runs as, named by a service and an account and kept by the system's
store: openkal-linux 0.27.4 through the Secret Service of the session's bus,
openkal-macos 0.24.3 through the keychain (its tool, `/usr/bin/security`, so an
item is not bound to the program that made it), openkal-windows 0.23.3 through
Credential Manager. Nothing waits for a person: a locked store answers
`kal_err_again`. openkal-image 0.7.4: the runner binds the interface, so an
image that imports `kal_secret_*` weakly reaches the store through okrun, and
an image run by an older runner finds the imports absent. openkal 0.26.1: a
start that states no preference about cost leaves the environment as it was
given (clause 7.17), in openkal-linux 0.27.3, openkal-macos 0.24.2 and
openkal-windows 0.23.2, which also names a started program as its starter
spelled its directories. openkal-musl 0.30.4:
`posix_spawn_file_actions_addclosefrom_np(&fa, 3)` starts a program with
nothing beyond the three streams; 0.30.5: `main` is given every argument and
`environ` every variable a program was started with. The two were arrays of 256
and 512 entries, and a program over the C library started with more was given
the first 255 and 511 without a word, in every group of the openkal 0.26 family
before this one (0.31.0 to 0.32.1; found through mcpplibs.os's hosted tests,
which start a program with 2004 arguments).

Platform 0.31.3 is a patch of the group with one member. openkal-image 0.7.3:
okrun's command line is a function of the runner (`okrun_main`), and the
carrier, as a package's runner, is that function, so it names itself the
loader through which an image's start of an image file goes. Under 0.31.2 the
carrier named no loader: on `i686-openkal`, whose runner is the carrier, an
image that started an image was refused (`ENOEXEC` from `posix_spawn`, status
127 in a copy that called exec; openkal-image#46). `checks/starts` starts
itself on that row in CI. The carrier and the tools are 0.7.3. No other member
changes.

Platform 0.31.2 is a patch of the group with one member. openkal-image 0.7.2: a
copy of the program ends as the copy ends itself. A library composes `fork` by
starting a context in a copy of the address space (openkal.space); the copy
holds the runner's memory and not the runner's task that waits for the requests
to end, and under 0.7.1 the copy's `kal_exit` waited for that task to return,
so a program an image started by fork and exec never ended (openkal-image#44).
The carrier and the tools are 0.7.2. No other member changes.

Platform 0.31.1 is a patch of the group with two members. openkal-image 0.7.1:
its runner joins its task that waits for the requests to end before it ends the
program, so the program ends with the image's tasks alone. Under GDB 15,
continued to the end of an image, the runner of 0.7.0 ended the program before
GDB resumed that task, and GDB stopped with "Couldn't get registers: No such
process" instead of the program's end. The runner takes the requests once the
image is loaded, so a start that is refused leaves them as they were. An image
file or an okb that an image starts is entered through the loader the program
names, held to the runner's signature requirements, and observes the vector
its starter gave; under 0.7.0 the system ran its bytes, and the start ended by
SIGSEGV on Linux. The image's name (`kal_env_image`) is absolute. The carrier
and the tools are 0.7.1. openkal-macos 0.24.1: a request acted on by a
context other than the program's first ends the program as the request. The
runner's task is such a context, and under 0.24.0 its call ended the program
with the status 143 before the request's own delivery in one run of two. No
other member changes.

Platform 0.31.0 is the openkal 0.26 family: openkal 0.26.0 (a start bounded by
the environment alone, a refused one `kal_err_no_space`; what an observation of a
unit answers, and where a unit is claimed), openkal-linux 0.27.0, openkal-macos
0.24.0, openkal-windows 0.23.0, openkal-freebsd 0.2.0, openkal-uefi 0.12.0,
openkal-dos and openkal-dos-tools 0.2.0 and openkal-svr4 0.3.0 (which claims
`openkal.process` and `openkal.space`, below); openkal-musl
0.30.0 and openkal-llvm-runtime 0.21.0 above them; and openkal-image 0.7.0, whose
runner, asked to end, names the openkal call each task of the image waits in
before it acts on the request. The layers, the carrier, the tools and the rows
name them. The build program links mcpp.plugins 0.26.1, whose mcpplibs.os 0.4.5
accepts openkal 0.26. The platform requires mcpp 2026.11.17.1, as 0.30.0 does.

Platform 0.30.1 states the program headers of `i686-svr4-musl` (no `PT_PHDR`,
which the kernel of System V/386 Release 4.0 refuses in a static executable); no
member changes. Platform 0.30.0 adds a row and a member: `i686-svr4-musl`, programs of UNIX
System V Release 4 and its descendants on i386, over openkal-svr4 0.1.0 (below).
In openkal-musl 0.29.10 and openkal-llvm-runtime 0.20.4 a system they do not know
takes the general selections, where the selections named systems; the rows served
before select what they selected. It requires mcpp 2026.11.17.1, from which a
platform package states a system.

Platform 0.29.2 is 0.29.1 with two members corrected, found by running a shell's
whole script on the UEFI and DOS rows: openkal-uefi 0.11.2 (on the release
profile a directory listing gave `f2.` for `f2.txt` and a rename was refused) and
openkal-musl 0.29.9 (`chdir` left the previous directory's handle open, and DOS
has 32; `/name` beneath a volume reached no directory).

Platform 0.29.0 to 0.29.2 require mcpp 2026.11.16.1. Every runner here that boots a
machine is enabled on request: the UEFI row's (QEMU and OVMF), the DOS row's
(DOSBox Staging), and, new, the hosted rows' runners on another system. FreeBSD
programs run in the FreeBSD virtual machine of xim's disk image packages (0.29.1:
`freebsd-disk-image` 14.5-1, whose profile runs the command in the directory of
the files a run delivers, `mcpp run --file`), and
an `x86_64-windows-musl` program runs through Wine on an x86_64 Linux machine.
Each fetches a machine image or an emulator, or makes a prefix in the home
directory, on its first use, so `mcpp run` names the runner and how to enable it
until a project or this machine does:

```toml
[target.x86_64-freebsd-musl]
platform = "openkal-platform@0.33.0"
runner   = { enabled = true }
```

The UEFI runner passes the program's arguments (`--`, with ovmf 9.2.4-4's Shell
profile, whose arguments dirun quotes for the Shell, so one with a blank arrives
whole; openkal-uefi 0.11.1 divides them from the load options, so runs of blanks
inside one are kept). The application's disk is a writable FAT32 image (dirun
0.6.0, `disk = "fat-image"`), so it can write files; openkal-uefi implements `openkal.fs` over the firmware's
file system and `openkal.random` over its RNG protocol, beneath openkal-musl
0.29.8. okrun is a host for `macos-x86_64` (the release build of openkal-macos
0.23.4 links) and `linux-i686` (built as `i686-linux-musl`), so `--systems all`
carries both.

A project overrides any group under `[target.<selector>]`, for example
`[target.'cfg(platform = "openkal")'.layers] "c++-abi" = false`, and selects
another platform, or none, with `platform = "..."` or `--platform`.

## Source debugging

Platform 0.24.0 retains the relocation information used by image 0.5.0's
debugger object. Debug information follows the selected build profile, including
custom profiles; the seal preserves ELF zlib compression. A profile with
`debug = false` produces no source debug information.

The `debuggee` runner supplies the command for a host debugger:

```bash
mcpp run --target x86_64-openkal --runner debuggee --print-launch
mcpp run --target x86_64-openkal --profile inspect --runner debuggee --print-launch
```

The second command uses a custom profile declared as follows:

```toml
[profile.inspect]
opt = 0
debug = true
split_debuginfo = "off"
```

The launch descriptor includes the runner, `--debugger`, the image, working
directory and environment. A debugger starts that command. GDB reads the JIT
interface; an LLDB session enables it with
`settings set plugin.jit-loader.gdb.enable on` before starting the program.
This named runner is a debugged program, not a board debug-server command.

The verified source-debugger combination is Linux x86-64 with the GDB and LLDB
bundled in CLion 2026.1.5.2. A release without DWARF retains symbol-level
breakpoints where its symbols remain. External debug sidecars and native
debugger frontends on other hosts are not qualified by this check.

## The hosted arrangement and the host graph

A host triple that selects this platform takes `[platform.hosted]`: the
toolchain, the C library and the C++ run-time of the family over the system's
own openkal implementation (`checks/hosted`). `[host] platform` selects it for
the host graph: build programs are then compiled as ok images of the machine's
architecture and run by okrun (`checks/host-graph`).

## Version group

`[platform.versions]` names one version of each package of the family. From
0.24.1 the packages name one another by compatible ranges (`^0.28.0`), and the
group chooses: mcpp 2026.11.7.1 and later resolve each member to the group's
version, and an earlier mcpp refuses a graph holding another version of one of
them, naming the group and the two remedies. A patch version of a member keeps
every symbol its previous patch defines.

A fix of one member is that member's release and a patch of this group. The
group is released as one index change:

```bash
python3 tools/family_release.py check            # tags, GitCode mirrors, the index
python3 tools/family_release.py defects          # open issues, for the release notes
python3 tools/family_release.py index ../mcpp-index   # the group's one index change
python3 tools/family_release.py exports openkal-platform@0.24.1 openkal-platform@0.24.2
```

`.github/workflows/family-release.yml` runs them on every change of the group:
it keeps the index change as an artifact, resolves an image of the group with
the released mcpp and the one under review over the candidate index, and
compares the global symbols of the C library and the C++ run-time with the
previous patch's.

## Checks

| Check | What it asserts |
|---|---|
| `mcpp test` | the test image runs on the machine's architecture; the other architecture is built |
| `checks/image` | a project without declarations builds, runs and packs (M2 and M3) |
| `checks/hosted` | the hosted arrangement runs on Linux, macOS and Windows; on Linux x86_64 also as `i686-linux-musl` and, under qemu-user, `riscv64-linux-musl`, each with the specification's conformance suite, `secret` included over a private session bus and a scratch gnome-keyring (0.32.2) |
| `checks/host-graph` | a build program runs as an ok image |
| `checks/snapshot` | a C++ program starts from a snapshot of its initialisers, and a start whose named value differs does not |
| `checks/i386` | an ok image of i386 is built in both modes, checked by okld and run by okrun built for i686-linux-musl; packed with `--systems dos-i686`, it runs as a DOS program |
| `checks/dos` | a program of i686-dos-musl runs in both modes under DOSBox Staging, with a 512 KiB recursion, and states a 1 MiB stack (technical experiment only) |
| `checks/svr4` | a program of i686-svr4-musl runs in both modes under ibcs-us (an emulation of the System V i386 interface), then as Solaris and as OpenServer 5: files made, renamed, listed in parts and removed (0.30.0) |
| family release | the group's members are tagged and mirrored, both mcpp releases resolve an image of it, and a patch removes no symbol |
