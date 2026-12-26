# Contributing to Belqen-OS

Thank you for your interest in contributing to **Belqen-OS** and its default applications.

This repository branch contains the OS environment and default applications only. Belqen-Kernel is maintained separately in the `kernel` branch. Belqen is an experimental project focused on learning, experimentation, and operating-system development.

Contributions, discussions, bug reports, and ideas are welcome when they follow the project's guidelines and license.

## Before Contributing

Please read:

- [`README.md`](README.md)
- [`LICENSE`](LICENSE)
- [`CODE_OF_CONDUCT.md`](CODE_OF_CONDUCT.md)
- [`SECURITY.md`](SECURITY.md)

By contributing, you agree to follow the **Belqen Custom Non-Commercial License (BCNCL)** and the applicable project guidelines.

## Branch Structure

Belqen is organized into three branches:

| Branch | Contents |
| --- | --- |
| `main` | Belqen-Kernel, Belqen-OS, and the default applications |
| `kernel` | Belqen-Kernel only |
| `os` | Belqen-OS and the default applications |

Changes submitted to this branch should concern Belqen-OS, its default applications, or supporting files required to build, test, integrate, or document these components. Kernel implementation changes belong in the `kernel` branch.

## Default Applications

The default applications currently included in this branch are:

- **DiskManager** — disk-management application
- **FileBrowser** — file-browsing application
- **Logs** — log-viewing application

Application features and interfaces are under development and may change.

## License Requirements

All contributions must comply with the BCNCL. Contributing does not grant additional rights to use, modify, distribute, or process Belqen source code.

Pay particular attention to the license requirements concerning:

- Attribution
- Non-commercial use
- Derivative works
- Redistribution
- License preservation
- Artificial intelligence processing
- AI-generated source code

If you are unsure whether a proposed contribution complies with the BCNCL, read [`LICENSE`](LICENSE) before submitting it.

## Source Code Contributions

Belqen's source code is intended to remain entirely human-written.

Do not submit AI-generated source code, AI-modified code, or source-code changes produced through prohibited AI processing of Belqen source code. Do not use AI coding assistants on the project where doing so would conflict with the BCNCL.

## What You Can Contribute

OS-branch contributions may include:

- Desktop, taskbar, and graphical user-interface improvements
- Window-management improvements
- Terminal functionality
- Application registry and launching
- DiskManager improvements
- FileBrowser improvements
- Logs improvements
- OS-side integration with Belqen-Kernel
- OS build-system improvements
- Testing and debugging information
- Documentation relevant to Belqen-OS and its applications
- Reproduction cases and technical discussions

Kernel implementation changes should be directed to the `kernel` branch instead.

Not every contribution will necessarily be accepted. Belqen is a personal and experimental project, and the Author may choose the project's direction.

## Reporting Bugs

Before opening an issue, check whether the problem has already been reported.

When reporting an OS or application bug, include as much useful information as possible:

- What happened
- What you expected to happen
- Steps to reproduce the problem
- The affected OS component or application
- Relevant hardware or virtual-machine configuration
- Relevant logs or output
- The affected commit or version, if known

Do not publicly disclose security vulnerabilities. Follow [`SECURITY.md`](SECURITY.md) for private reporting.

## Pull Requests

Before opening a pull request:

1. Make sure the changes are relevant to Belqen-OS or its default applications.
2. Make sure the changes comply with the BCNCL.
3. Test the changes where reasonably possible.
4. Keep the changes focused.
5. Explain what changed and why.
6. Include relevant testing information.
7. Make sure you have the right to submit the contribution.

Pull requests may be reviewed, modified, rejected, or closed at the Author's discretion.

## Documentation Contributions

Documentation contributions are welcome. Documentation should be accurate, clear, and consistent with the OS branch. Documentation contributions must also comply with the BCNCL where applicable.

## Security Contributions

Do not create a public issue containing sensitive vulnerability information. Follow the private reporting process in [`SECURITY.md`](SECURITY.md).

Security research should only be performed on systems, hardware, networks, or services that you own or have explicit permission to test.

## Contributor Rights

By submitting a contribution, you confirm that:

- You have the right to submit it.
- It does not knowingly violate another person's rights.
- It complies with the BCNCL.
- You understand that accepted contributions may become part of Belqen and its qualifying derivative works.

Submitting a contribution does not guarantee acceptance or merging.

## Code Review

Contributions may be reviewed for:

- Correctness
- Stability
- Security
- Compatibility
- Maintainability
- Consistency with Belqen-OS and its applications
- Compliance with the BCNCL

The Author may request changes before accepting a contribution.

## Questions

If you are unsure whether a change belongs in this branch, start a Discussion before submitting a pull request.

For kernel-specific changes, use the `kernel` branch. For security-related questions or vulnerabilities, follow [`SECURITY.md`](SECURITY.md).

Thank you for taking the time to contribute to Belqen-OS.

---

Copyright © 2026 lexyleinchen.

All rights reserved except for the rights expressly granted by the BCNCL.