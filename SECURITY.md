# Security Policy

## Belqen-Kernel

Thank you for helping keep **Belqen-Kernel** secure.

This repository branch contains the kernel portion of Belqen only. It does not contain Belqen-OS or the default applications. Belqen-Kernel is an experimental project for learning, experimentation, and low-level systems development. It is in development and is **not production-ready**, so security issues may exist.

## Reporting a Vulnerability

Please report potential security vulnerabilities privately before making them public.

### Preferred method

Use GitHub's **Private Vulnerability Reporting** feature, available through the repository's **Security** tab and the **Report a vulnerability** option.

### Alternative method

If private vulnerability reporting is unavailable, contact the Author by email:

**[lexyfischer@web.de](mailto:lexyfischer@web.de)**

If you are unsure whether an issue is security-related, report it anyway.

## What to Report

Reports may concern kernel components such as:

- Kernel privilege and protection boundaries
- Memory corruption and memory-management flaws
- Buffer overflows and out-of-bounds memory access
- Use-after-free vulnerabilities
- Process or thread isolation
- System-call handling
- Interrupt and exception handling
- Device-driver vulnerabilities
- PCI, USB, PS/2, or storage-related security issues
- Networking and packet/protocol parsing
- Boot and kernel initialization
- Information disclosure
- Denial-of-service issues affecting kernel security
- Bugs that could permit unintended code execution or privilege escalation

This policy is scoped to the contents of the `kernel` branch. Issues in Belqen-OS or its default applications should be reported through the appropriate repository or branch process.

## What to Include

Where possible, include:

- A description of the vulnerability
- The affected kernel component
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

Security fixes may be released through the normal Belqen development and release channels. A fix may require changes to kernel code, drivers, system interfaces, or other kernel-level components.

## Supported Versions

Belqen-Kernel is under active development and has no long-term-support release policy.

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

Kernel code can interact directly with hardware, memory, storage, and networking. Use an environment in which unexpected failures can be safely contained.

## AI and Security Reports

The BCNCL contains an **Artificial Intelligence Prohibition**. It prohibits providing Belqen source code or qualifying derivative-work source code to AI systems for analysis, debugging, explanation, modification, code review, or other AI processing.

Security researchers and contributors must ensure that their handling of Belqen source code complies with the BCNCL. This policy does not modify or override the license.

## Scope

This policy covers kernel-related material in this branch, including:

- Belqen-Kernel source code
- Kernel initialization and boot components
- Kernel-level device drivers
- System calls and user-mode boundary code implemented in the kernel
- Process and thread management
- Memory management
- Interrupt and exception handling
- Kernel networking
- Kernel storage and device subsystems
- Kernel build and test components

Belqen-OS and the default applications are maintained separately from this kernel-only branch and are outside this branch's direct scope. Third-party software, hardware, dependencies, and external services are not directly maintained by the Author unless explicitly stated otherwise.

## License

Belqen-Kernel is distributed under the **Belqen Custom Non-Commercial License (BCNCL) v1.0**.

Security research, vulnerability reports, contributions, and derivative works must comply with the applicable license terms. See [`LICENSE`](LICENSE) for the complete license.

## Acknowledgements

The Author may publicly acknowledge security researchers who responsibly report vulnerabilities. If you prefer to remain anonymous, please say so when submitting the report.

---

Copyright © 2026 lexyleinchen.

All rights reserved except for the rights expressly granted by the BCNCL.
