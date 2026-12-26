# Belqen

**Belqen is a custom operating-system and kernel project.**

Belqen stands for **Base Environment for Learning, Questioning, Engineering, and Noticing**.

The `main` branch brings together all three parts of the project: Belqen-Kernel, Belqen-OS, and the default applications. It represents the integrated Belqen system rather than either of the component-only branches.

## Project and Branch Structure

Belqen is maintained across three branches:

| Branch | Contents |
| --- | --- |
| `main` | Belqen-Kernel, Belqen-OS, and the default applications |
| `kernel` | Belqen-Kernel only |
| `os` | Belqen-OS and the default applications |

Use `main` when working with or exploring the complete project. The `kernel` and `os` branches allow the two major parts to be developed separately.

## About Belqen-Kernel

Belqen-Kernel is the low-level foundation of Belqen. It is developed from the ground up for learning, experimentation, and low-level systems development.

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

## About Belqen-OS

Belqen-OS provides the operating-system environment built around Belqen-Kernel. Its OS-side components include the desktop and graphical user interface, taskbar, window management, terminal functionality, application registry, and application launching.

Belqen-OS is designed to work with the compatible Belqen-Kernel. The kernel provides low-level system functionality, while the OS environment provides the user-facing layer and default applications.

## Default Applications

The default applications included in the project are:

| Application | Purpose |
| --- | --- |
| DiskManager | Disk-management application |
| FileBrowser | File-browsing application |
| Logs | Log-viewing application |

The applications and their functionality are under development. Their exact features may change as the project evolves.

## Architecture

Belqen uses a **monolithic kernel architecture**, rather than a microkernel architecture.

Core operating-system services such as hardware communication, device drivers, memory management, interrupt handling, scheduling, and networking are implemented within the kernel or its core environment. Belqen-OS and its applications provide the higher-level operating-system environment around that kernel.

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

The `main` branch contains both the kernel and OS environment, together with the default applications. Build requirements, toolchain configuration, available targets, integration steps, and output paths are determined by the Makefile and build configuration in the current revision.

Before building, inspect the repository's build files and instructions to determine:

- Required compiler and toolchain
- Required assembler and linker
- Available Make targets
- Whether the build performs kernel and OS integration automatically
- Whether an ISO or other bootable artifact target is available
- The output location of generated files

The kernel development environment may use a GCC/G++ cross-compiler, GNU `ld`, NASM, and GNU Make. Use the exact toolchain prefix and target configuration expected by the current build files.

Do not assume target names or output paths that are not present in the current Makefile. Check the build configuration before running a target.

## Releases

Release assets may differ by branch and release. Check the release notes and asset descriptions to determine whether an artifact contains the complete Belqen system or only one component. A complete system image should include compatible kernel components, the OS environment, and the default applications.

## Development Status

**Status: In Development**

Belqen is experimental and is not production-ready. Its architecture, interfaces, features, and implementation may change without notice. Features may be incomplete, unstable, or subject to significant changes.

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