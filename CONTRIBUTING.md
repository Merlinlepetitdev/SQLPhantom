# Contributing to SQLPhantom

Thank you for your interest in contributing to SQLPhantom!

SQLPhantom is an experimental cybersecurity research project. Contributions, suggestions, bug reports, and documentation improvements are welcome.

This document explains how to contribute to the project.

## 1. Before Contributing

Before submitting a contribution, please:

- Read the project's `README.md`.
- Review the `LICENSE` file.
- Read `SECURITY.md` before reporting security vulnerabilities.
- Make sure your contributions comply with applicable laws and responsible cybersecurity practices.

SQLPhantom is intended for educational purposes, cybersecurity research, and testing in controlled environments.

## 2. What Can You Contribute?

Contributions are welcome in several areas:

- **Bug fixes:** Identify and fix software issues.
- **Code improvements:** Improve readability, maintainability, and code quality.
- **Network communication:** Improve the reliability and handling of network connections.
- **Database:** Improve SQLite integration and database management.
- **Documentation:** Correct, clarify, or expand project documentation.
- **Architecture:** Suggest improvements to the project's structure and design.
- **Testing:** Improve testing and error detection.

All contributions must remain consistent with the project's purpose and responsible-use principles.

## 3. Development Guidelines

To maintain code quality, contributors should follow these guidelines:

- Use clear and descriptive variable and function names.
- Keep functions focused on a single responsibility.
- Avoid unnecessary code duplication.
- Handle errors explicitly, especially in network and database operations.
- Release allocated memory and system resources properly.
- Avoid introducing unnecessary dependencies.
- Keep changes as small and understandable as possible.

For C development:

- Follow consistent formatting and indentation.
- Check return values from system and library functions.
- Avoid unsafe memory operations.
- Ensure proper socket and resource cleanup.

## 4. Testing

Before submitting changes:

- Compile the project successfully.
- Test the modified components.
- Verify that existing functionality is not unintentionally broken.
- Test network and database features only in controlled environments.
- Do not test against systems without explicit authorization.

Include relevant information about the tests performed in your pull request.

## 5. Submitting a Contribution

The recommended contribution workflow is:

1. Fork the repository.
2. Create a separate branch for your changes.
3. Implement your modifications.
4. Test your changes.
5. Commit your work with a clear and descriptive message.
6. Open a Pull Request.

Example branch names:

- `feature/database-improvements`
- `fix/socket-error-handling`
- `docs/readme-update`

Example commit messages:

- `Fix: improve socket error handling`
- `Docs: update installation instructions`
- `Refactor: improve database management`

## 6. Pull Request Guidelines

When opening a Pull Request, please include:

- A clear title describing your changes.
- A description of what was modified.
- The reason for the changes.
- Any relevant tests performed.
- Screenshots or logs when they help explain the modification.

Keep pull requests focused on a specific improvement whenever possible.

Contributions may be reviewed, modified, or rejected if they do not meet the project's standards.

## 7. Security and Responsible Use

SQLPhantom is an experimental cybersecurity research project.

Contributions must respect the following principles:

- Do not introduce malicious functionality.
- Do not include unauthorized access mechanisms.
- Do not target systems without explicit authorization.
- Do not publish credentials, private keys, tokens, or other sensitive information.
- Do not submit real-world personal data or confidential information.

Security vulnerabilities affecting SQLPhantom itself should be reported according to the instructions in `SECURITY.md`, rather than publicly disclosed through an issue.

## 8. Code of Conduct

All contributors are expected to:

- Be respectful and constructive.
- Accept technical feedback.
- Explain suggestions clearly.
- Avoid harassment, discrimination, or personal attacks.
- Focus discussions on improving the project.

## 9. Final Notes

SQLPhantom is an experimental project under active development.

Not every suggestion or contribution will necessarily be accepted. Decisions will be based on technical quality, project direction, maintainability, and responsible use.

Thank you for helping improve SQLPhantom!

**SQLPhantom Contributors**