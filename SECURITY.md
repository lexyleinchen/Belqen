# Security Policy

## Belqen

Thank you for helping keep **Belqen** secure.

The `main` branch contains the integrated project: Belqen-Kernel, Belqen-OS, and the default applications. Belqen is experimental and is **not production-ready**, so security issues may exist.

## Reporting a Vulnerability

Please report potential security vulnerabilities privately before making them public.

### Preferred method

Use GitHub's **Private Vulnerability Reporting** feature, available through the repository's **Security** tab and the **Report a vulnerability** option.

### Alternative method

If private vulnerability reporting is unavailable, contact the Author by email:

**[lexyfischer@web.de](mailto:lexyfischer@web.de)**

If you are unsure whether an issue is security-related, report it anyway.

## What to Report

Reports may concern any project component in this branch, including:

- Kernel initialization and core functionality
- Hardware and device communication
- PS/2 keyboard and mouse support
- Framebuffer and display handling
- Memory and system management
- PCI, IDE/storage, and USB support
- Interrupt and exception handling
- Scheduling, processes, threads, user mode, and system calls
- Networking, including ARP, IPv4, and IPv6
- Desktop and graphical user-interface components
- Window management and taskbar functionality
- Terminal functionality
- Application registry and launching
- DiskManager
- FileBrowser
- Logs
- Kernel/OS interfaces and integration
- Build, packaging, and boot-related components

For issues involving third-party software, hardware, dependencies, or external services, clearly identify the relevant component. These are not directly maintained by the Author unless explicitly stated otherwise.

## What to Include

Where possible, include:

- A description of the vulnerability
- The affected component
- The affected version or commit
- Steps to reproduce the issue
- A minimal proof of concept, if appropriate
- Expected and actual behavior
- Possible security impact
- Relevant logs or debugging information
- Known workarounds

Do not include unnecessary personal or sensitive information.

## Responsible Disclosure

Please allow reasonable time for investigation and remediation before publicly disclosing a vulnerability.

After investigation and, where appropriate, a fix, the issue and its resolution may be publicly documented. Disclosure timing may depend on severity, fix availability, and remediation complexity.

## Security Updates

Security fixes may be released through the normal Belqen development and release channels. A fix may require changes to the kernel, OS environment, bundled applications, interfaces, or integration points between components.

## Supported Versions

Belqen is under active development and has no long-term-support release policy.

| Version | Security Support |
| --- | --- |
| Current development version | Supported where practical |
| Older development versions | No guaranteed support |
| Modified forks | Not officially supported |

Forks and derivative works are responsible for handling security issues in their own versions while complying with the **Belqen Custom Non-Commercial License (BCNCL)**.

## Security Research

Security research, vulnerability discovery, debugging, and experimentation are welcome when conducted responsibly.

Only test systems, hardware, networks, or services that you own or have explicit permission to test. Recommended isolated environments include:

- Virtual machines
- Emulators
- Dedicated test hardware
- Isolated networks
- Disposable development environments

Belqen may interact directly with hardware, storage, files, applications, and network interfaces. Use an environment in which unexpected failures can be safely contained.

## AI and Security Reports

The BCNCL contains an **Artificial Intelligence Prohibition**. It prohibits providing Belqen source code or qualifying derivative-work source code to AI systems for analysis, debugging, explanation, modification, code review, or other AI processing.

Security researchers and contributors must ensure that their handling of Belqen source code complies with the BCNCL. This policy does not modify or override the license.

## Scope

This policy covers the integrated material in the `main` branch, including:

- Belqen-Kernel and kernel subsystems
- Belqen-OS and its graphical/user environment
- DiskManager, FileBrowser, and Logs
- Kernel/OS interfaces and integration
- Build and packaging components included in this branch

Third-party software, hardware, dependencies, and external services are not directly maintained by the Author unless explicitly stated otherwise.

## License

Belqen is distributed under the **Belqen Custom Non-Commercial License (BCNCL) v1.0**.

Security research, vulnerability reports, contributions, and derivative works must comply with the applicable license terms. See [`LICENSE`](LICENSE) for the complete license.

## Acknowledgements

The Author may publicly acknowledge security researchers who responsibly report vulnerabilities. If you prefer to remain anonymous, please say so when submitting the report.

---

Copyright © 2026 lexyleinchen.

All rights reserved except for the rights expressly granted by the BCNCL.