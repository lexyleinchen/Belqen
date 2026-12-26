# Belqen-Kernel

**Belqen-Kernel is the kernel-only branch of the Belqen project.**

Belqen stands for **Base Environment for Learning, Questioning, Engineering, and Noticing**.

This branch contains the Belqen kernel and its kernel-level components only. It does **not** contain Belqen-OS, the default applications, or the complete graphical/user environment.

## Project and Branch Structure

Belqen is maintained across three branches:

| Branch | Contents |
| --- | --- |
| `main` | Complete project: Belqen-Kernel, Belqen-OS, and the default applications |
| `kernel` | Belqen-Kernel only |
| `os` | Belqen-OS and the default applications |

The `kernel` branch is intended for work on the kernel independently of the operating-system environment and default applications. The `os` branch contains the OS and default applications; `main` brings the complete project together.

## About Belqen-Kernel

Belqen-Kernel is the core kernel of the Belqen project. It is developed from the ground up for learning, experimentation, and low-level systems development.

Kernel-level areas of development include:

- Kernel initialization and core functionality
- Hardware and device communication
- PS/2 controller support
- PS/2 keyboard input and scancode handling
- PS/2 mouse input and movement
- Framebuffer support
- Memory and system management
- Low-level C/C++ and assembly development
- Custom build systems and tooling
- PCI device support
- IDE/storage support
- USB subsystem
- Work/task scheduling
- Networking, including ARP, IPv4, and IPv6
- Interrupt and exception handling
- Processes and threads
- User-mode execution and system calls

This list describes areas of kernel development; it does not imply that every feature is complete or fully functional.

## Architecture

Belqen uses a **monolithic kernel architecture**, rather than a microkernel architecture.

Core operating-system services such as hardware communication, device drivers, memory management, interrupt handling, scheduling, and networking are implemented within the kernel or its core environment.

This architecture supports the project's goal of exploring low-level operating-system design and how system components interact with the kernel.

## Source Code

The Belqen source code is **100% human-written**.

The source code was created by the Author, **lexyleinchen**, without generative AI, AI coding assistants, AI-generated source code, or AI-generated source-code modifications.

AI assistance has been used only for documentation wording and other non-source-code text. It has not been used to write or modify Belqen source code.

## License

Belqen is distributed under the **Belqen Custom Non-Commercial License (BCNCL) v1.0**.

See [`LICENSE`](LICENSE) for the complete terms.

Important restrictions include:

- Credit must be given to **lexyleinchen**.
- Commercial use is prohibited without the Author's prior written permission in a physical document personally signed by the Author.
- Selling, licensing, renting, leasing, monetizing, or commercially exploiting Belqen or qualifying derivative works is prohibited without that permission.
- Forks and qualifying derivative works remain subject to the BCNCL.
- The license and its restrictions must not be removed or bypassed.
- AI processing of Belqen source code is prohibited.
- AI-generated source code may not be added to Belqen or qualifying derivative works.

Read the full [`LICENSE`](LICENSE) before using, modifying, forking, or distributing this project.

## Building

This branch contains the kernel only. Build requirements and available targets are determined by the Makefile and toolchain configuration in this branch.

The project's kernel build environment may require:

- GCC cross-compiler
- G++ cross-compiler
- GNU `ld` from the cross-compilation toolchain
- NASM
- GNU Make

Use a cross-compiler configured for the target architecture rather than the host system's default compiler.

From the repository directory, the usual Make targets are:

```bash
make clean
make
```

If this branch's Makefile provides an ISO target, it can be invoked with:

```bash
make iso
```

The `make` target builds the kernel components defined by this branch. An ISO target, when present, packages the output supported by this branch; it should not be assumed to include Belqen-OS or the default applications.

Check the Makefile and project build instructions for the exact target names, output paths, and toolchain prefix used by the current revision.

## Releases

Release assets may differ by branch and release. Check the release notes and asset descriptions to determine whether an artifact is a kernel test image or a complete Belqen-OS image. Do not assume that a kernel-branch artifact includes the OS or default applications.

## Development Status

**Status: In Development**

Belqen-Kernel is experimental and is not production-ready. Its architecture, interfaces, features, and implementation may change without notice. Features may be incomplete, unstable, or subject to significant changes.

## Author

**lexyleinchen**

Belqen is independently developed as a custom operating-system and kernel project.

## AI Documentation Disclosure

Parts of the project's documentation and repository support files were drafted with assistance from generative AI. This applies only to documentation, wording, structure, repository metadata, templates, and other non-source-code text.

All AI-assisted text was reviewed by the Author, **lexyleinchen**, and edited where necessary.

The Belqen source code remains **100% human-written**. No AI-generated source code or AI-generated source-code modifications have been added to Belqen.

## Copyright

Copyright © 2026 lexyleinchen.

All rights reserved except for the rights expressly granted by the BCNCL.

See [`LICENSE`](LICENSE) for the complete license terms.
