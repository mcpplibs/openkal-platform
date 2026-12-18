# openkal-platform

The platform package of openkal (mcpp SPEC-013). It states, in its
`mcpp.toml`, the configuration of the targets `x86_64-openkal` and
`aarch64-openkal`: the toolchain, the C library, the C++ run-time, the
compiler run-time, the tools, the flags, the link, the seal, the runner and
the carrier of a self-contained program. mcpp selects it for both targets
through its target table, so a project for an ok image declares nothing but
its sources:

```toml
[package]
name    = "app"
version = "0.1.0"
```

```bash
mcpp run  --target x86_64-openkal      # built as app.oke, run by okrun
mcpp test --target aarch64-openkal
mcpp pack --target x86_64-openkal      # one package: every architecture, launchers
mcpp pack --target x86_64-openkal --mode self-contained   # the runner inside, nothing to install
mcpp pack --target x86_64-openkal --pkg-format single-file
mcpp pack --target x86_64-openkal --pkg-format okb        # one file okrun runs on any system
```

## What the platform states

| Group | Value |
|---|---|
| targets | `x86_64-openkal`, `aarch64-openkal`, `i686-openkal` (0.28.0) |
| toolchain | `llvm@23.1.3` |
| layers | `c-abi` openkal-musl (`posix`), `c++-abi` and `compiler-runtime` openkal-llvm-runtime |
| tools | `okld`, `okrun`, `okprof` (openkal-tools); `okdos` (openkal-dos-tools), the seal of the DOS row (0.28.0) |
| naming | `{name}.oke`, `lib{name}.okso` |
| runner | `okrun {}`, on a machine of the image's architecture; `hosts` the systems and architectures okrun is built for, where a package that needs it can run |
| runner `debuggee` | `okrun --debugger {}` for a host debugger (0.24.0) |
| carrier | openkal-run, section `.oke`, entry `carrier/main.cpp`: with nothing carried the runner of a package, with an image or a zip of images the program that runs them from memory |
| plugin | `build.mcpp` provides the `okb` package format through `okld bundle --package` and selects the toolchain program used by the image seal |
| hosted | the toolchain and the layers for the host triples, over the system's openkal implementation |
| versions | the release group of the openkal family |

The build flags (hardening, TLS, sections), the link and the seal are in
[the design notes](docs/design.md#what-the-platform-states).

## The version group

`[platform.versions]` names one version of each package of the family, and mcpp resolves each
member to it. 0.33.0 is the openkal 0.27.1 family: openkal-linux 0.28.1, openkal-macos 0.25.1,
openkal-windows 0.24.1, openkal-freebsd 0.3.1 (with `openkal.event`), openkal-musl 0.31.0,
openkal-llvm-runtime 0.22.0 and openkal-image 0.8.0. 0.33.1 moves openkal-llvm-runtime to 0.22.1,
in which either separator separates beneath a volume, as the C library reads it; 0.33.2 moves it to
0.22.2, in which the normal form of such a name writes its root directory as `/`. 0.33.3 moves
openkal-image to 0.8.1, whose okrun starts what a name's launch record states, and its runner states
`argv0`, so a package's launcher tells the image the name it was started under. The group is
released as one index change (`tools/family_release.py`).

## Checks

`mcpp test` runs the test image; `checks/` build and run an image project without declarations,
the hosted arrangement on Linux, macOS and Windows with the specification's conformance suite,
a build program as an image, snapshots, i386, DOS and System V rows.

## Documentation

- [Design notes](docs/design.md): everything the platform states, source debugging, the hosted
  arrangement and the host graph, the version group and its release, the checks.
- [Changes](docs/changes.md): what each release changed.

## License

Apache-2.0.
