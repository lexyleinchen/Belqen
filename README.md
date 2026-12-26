# Belqen-OS

**Belqen-OS is the reference operating-system environment and default application collection of the Belqen project.**

Belqen stands for **Base Environment for Learning, Questioning, Engineering, and Noticing**.

This branch contains **Belqen-OS and its default applications only**. It does not contain the Belqen-Kernel implementation. The kernel is maintained separately in the `kernel` branch.

## Project and Branch Structure

Belqen is maintained across three branches:

| Branch | Contents |
| --- | --- |
| `main` | Complete project: Belqen-Kernel, Belqen-OS, and the default applications |
| `kernel` | Belqen-Kernel only |
| `os` | Belqen-OS and the default applications |

The `os` branch focuses on the operating-system environment and its bundled applications. The `kernel` branch contains the kernel implementation, while `main` brings the complete project together.

## About Belqen-OS

Belqen-OS is the reference operating-system environment built around Belqen-Kernel. It provides the user-facing environment and the default applications included with the project.

The OS-side project includes work on areas such as:

- Graphical operating-system environment
- Desktop and taskbar
- Terminal functionality
- Application system and app registry
- Desktop application icons
- Window and user-interface system
- Integration with Belqen-Kernel
- Default applications

## Default Applications

The default applications currently included in this branch are:

| Application | Purpose |
| --- | --- |
| DiskManager | Disk-management application |
| FileBrowser | File-browsing application |
| Logs | Log-viewing application |

The applications and their functionality are under development. Their exact features may change as the project evolves.

## Relationship with Belqen-Kernel

Belqen-OS is designed to operate with Belqen-Kernel. The kernel provides the low-level foundation, while this branch contains the OS environment and default applications built around it.

This repository branch does **not** contain the kernel implementation. Kernel development takes place in the `kernel` branch. The `main` branch combines the kernel, operating-system environment, and default applications.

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

This branch contains Belqen-OS and its default applications, but not the kernel implementation. Building or packaging the complete system may therefore require the corresponding kernel components from the project's integrated build or `main` branch.

Build requirements, toolchain configuration, available targets, and output paths depend on the Makefile and build configuration present in this branch.

Before building, inspect the repository's build files and instructions to determine:

- Required compiler and toolchain
- Required kernel build artifacts or integration steps
- Available Make targets
- Whether this branch can produce a standalone artifact or must be integrated with the kernel
- The output location of generated files

Do not assume that a build from this branch alone produces a complete bootable operating system.

## Releases

Release assets may differ by branch and release. Check the release notes and asset descriptions to determine whether an artifact contains only OS-side components or the complete Belqen system.

A complete bootable Belqen-OS release requires the compatible kernel as well as the OS environment and default applications.

## Development Status

**Status: In Development**

Belqen-OS and its default applications are experimental and are not production-ready. Their architecture, interfaces, features, and implementation may change without notice. Features may be incomplete, unstable, or subject to significant changes.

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