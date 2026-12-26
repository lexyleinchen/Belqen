# Security Policy

## Belqen-OS

Thank you for helping keep **Belqen-OS** secure.

This repository branch contains Belqen-OS and its default applications only. It does not contain the Belqen-Kernel implementation. Belqen-OS is an experimental project for learning, experimentation, and operating-system development. It is in development and is **not production-ready**, so security issues may exist.

## Reporting a Vulnerability

Please report potential security vulnerabilities privately before making them public.

### Preferred method

Use GitHub's **Private Vulnerability Reporting** feature, available through the repository's **Security** tab and the **Report a vulnerability** option.

### Alternative method

If private vulnerability reporting is unavailable, contact the Author by email:

**[lexyfischer@web.de](mailto:lexyfischer@web.de)**

If you are unsure whether an issue is security-related, report it anyway.

## What to Report

Reports may concern OS-side components in this branch, including:

- Desktop and graphical user-interface components
- Window-management functionality
- Terminal functionality
- Application launching and app registry
- Desktop application integration
- DiskManager
- FileBrowser
- Logs
- File and disk access performed by OS applications
- Application-level permission or access-control problems
- Unsafe handling of input or application data
- Information disclosure
- Denial-of-service issues affecting the OS environment or bundled applications
- Bugs that could permit unintended access or execution through OS-side components

Kernel implementation vulnerabilities belong to the `kernel` branch and should be reported through the appropriate kernel repository or reporting process. If an issue crosses the OS/kernel boundary, describe the affected OS-side component and the observed interaction without publicly exposing sensitive details.

## What to Include

Where possible, include:

- A description of the vulnerability
- The affected application or OS component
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

Security fixes may be released through the normal Belqen development and release channels. Fixes may require changes to OS components, bundled applications, interfaces, or integration points with Belqen-Kernel.

## Supported Versions

Belqen-OS is under active development and has no long-term-support release policy.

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

Belqen-OS may interact with storage, files, applications, hardware, and kernel services. Use an environment in which unexpected failures can be safely contained.

## AI and Security Reports

The BCNCL contains an **Artificial Intelligence Prohibition**. It prohibits providing Belqen source code or qualifying derivative-work source code to AI systems for analysis, debugging, explanation, modification, code review, or other AI processing.

Security researchers and contributors must ensure that their handling of Belqen source code complies with the BCNCL. This policy does not modify or override the license.

## Scope

This policy covers OS-side material in this branch, including:

- Belqen-OS components
- Desktop, taskbar, and graphical user interface
- Window and application-management systems
- Terminal functionality
- Application registry and launching
- DiskManager
- FileBrowser
- Logs
- OS-side integration and build components included in this branch

The Belqen-Kernel implementation is maintained separately and is outside this branch's direct scope. Third-party software, hardware, dependencies, and external services are not directly maintained by the Author unless explicitly stated otherwise.

## License

Belqen-OS and its default applications are distributed under the **Belqen Custom Non-Commercial License (BCNCL) v1.0**.

Security research, vulnerability reports, contributions, and derivative works must comply with the applicable license terms. See [`LICENSE`](LICENSE) for the complete license.

## Acknowledgements

The Author may publicly acknowledge security researchers who responsibly report vulnerabilities. If you prefer to remain anonymous, please say so when submitting the report.

---

Copyright © 2026 lexyleinchen.

All rights reserved except for the rights expressly granted by the BCNCL.