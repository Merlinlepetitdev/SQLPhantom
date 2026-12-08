# SQLPhantom

> Experimental offensive cybersecurity research project written in C, focused on network communications and security mechanisms in controlled environments.

## Overview

SQLPhantom is a personal experimental prototype developed in C for Windows.

Its purpose is to explore concepts related to offensive cybersecurity and network communications, including:

- TCP communication between multiple programs.
- Socket creation and management using Winsock.
- Research into SQL injection vulnerabilities.
- Analysis of network filtering mechanisms.
- Connection management and network error handling.
- Client-server architectures and relay systems.

## Architecture

The project is built around several components:

- **Client**: Handles network communications.
- **Server / Relay**: Receives and forwards data between components.
- **TCP Communication**: Provides the transport layer between the different components.

The architecture is experimental and may evolve over time.

## Technologies

| Technology | Purpose |
|---|---|
| C | Main programming language |
| Winsock2 | Network communications |
| TCP | Data transport |
| SQLite | SQL experimentation |
| Windows API | Windows system interaction |
| Git | Version control |

## Project Status

**Status: Experimental — Under Development.**

SQLPhantom is a personal research and learning project.

The prototype is not considered stable, audited, or suitable for production use.

Some sensitive features are not included in the public version.

## Responsible Use

SQLPhantom is intended for cybersecurity research, learning, and security testing in isolated environments or systems for which explicit authorization has been granted.

All experiments must comply with applicable laws and the permissions granted by system owners.

## Contributions

Contributions are welcome, including:

- Bug reports.
- Code reviews.
- Architecture suggestions.
- Documentation improvements.

Please read `CONTRIBUTING.md` before submitting a contribution.

## Security

To report a security vulnerability in this project, please refer to `SECURITY.md`.

Never publish secrets, passwords, private keys, or personal information in GitHub issues.

## License

Please refer to the `LICENSE` file for the terms and conditions governing the use, modification, and distribution of this project.

## Dependencies

- C compiler (MSVC)
- SQLite 3
- Windows SDK
- Winsock2

### SQLite

SQLPhantom uses SQLite 3 for database management.

SQLite is in the public domain.

Official website: https://sqlite.org/
Copyright information: https://sqlite.org/copyright.html