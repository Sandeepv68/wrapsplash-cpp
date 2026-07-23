# Contributing to WrapSplash++

Thank you for your interest in contributing to WrapSplash++! This document provides guidelines and steps for contributing.

## How to Contribute

### Reporting Bugs

1. Check the [existing issues](https://github.com/Sandeepv68/wrapsplash-cpp/issues) to avoid duplicates
2. Create a new issue using the **Bug Report** template
3. Include:
   - A clear and descriptive title
   - Steps to reproduce the issue
   - Expected behavior
   - Actual behavior
   - Environment details (OS, compiler version, etc.)

### Suggesting Features

1. Check the [existing issues](https://github.com/Sandeepv68/wrapsplash-cpp/issues) for similar suggestions
2. Create a new issue using the **Feature Request** template
3. Clearly describe the feature and its use case

### Code Contributions

1. Fork the repository
2. Create a feature branch from `master`:
   ```sh
   git checkout -b feature/your-feature-name
   ```
3. Make your changes
4. Ensure your code follows the project's style guidelines
5. Add or update tests as needed
6. Update documentation if applicable
7. Commit your changes with a clear message
8. Push to your fork and create a Pull Request

## Development Setup

### Prerequisites

- C++17 compatible compiler
- CMake 3.14+
- vcpkg or Conan package manager

### Building

```sh
git clone https://github.com/Sandeepv68/wrapsplash-cpp.git
cd wrapsplash-cpp
mkdir build && cd build
cmake -DWRAPSLASH_BUILD_TESTS=ON ..
cmake --build .
```

### Running Tests

```sh
cd build
ctest
```

## Code Style

- Follow C++17 best practices
- Use `camelCase` for function names
- Use `PascalCase` for class names
- Keep functions focused and reasonably sized
- Add comments for complex logic
- Ensure all public APIs have documentation

## Commit Messages

- Use present tense ("Add feature" not "Added feature")
- Use imperative mood ("Move cursor to..." not "Moves cursor to...")
- Keep the first line under 72 characters
- Reference issues and pull requests when relevant

## Pull Request Guidelines

1. Update the README.md with details of changes if applicable
2. Update the CHANGELOG.md
3. Ensure all tests pass
4. Keep pull requests focused on a single change
5. Reference any related issues

## Questions?

If you have questions, feel free to open an issue or reach out to the maintainers.
