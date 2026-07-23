# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added
- CONTRIBUTING.md
- CODE_OF_CONDUCT.md
- SECURITY.md
- PULL_REQUEST_TEMPLATE.md
- Issue templates

## [1.0.0] - 2024-01-01

### Added
- Initial C++ port of wrapsplash TypeScript library
- Synchronous API with exception-based error handling
- C++17 with `std::optional` for optional parameters
- CMake build system with vcpkg and Conan package support
- Automatic retry with configurable timeout
- SHA256 request header verification using OpenSSL
- Complete Unsplash API coverage (Users, Photos, Search, Collections, Stats, OAuth)
- GoogleTest unit test suite
- Cross-platform support (Linux, macOS, Windows)

[Unreleased]: https://github.com/Sandeepv68/wrapsplash-cpp/compare/v1.0.0...HEAD
[1.0.0]: https://github.com/Sandeepv68/wrapsplash-cpp/releases/tag/v1.0.0
