## Secure Warning Demo

This repository holds a small CMake-based C++ project built to train a new team on secure coding practices. The sample program deliberately violates common hardening flags and clang-tidy checks inspired by OWASP/CERT guidance, including multithreaded data races. Instructors can use the code to illustrate how modern toolchains and IDEs surface hygiene issues, then walk through progressive remediation.

### Build and Analyze

The project enables AddressSanitizer and UndefinedBehaviorSanitizer for diagnostic configurations (Debug, RelWithDebInfo). Release builds are left unsanitized to mirror typical production guidance.

```sh
cmake -S . -B build/debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build/debug

cmake -S . -B build/relwithdebinfo -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build/relwithdebinfo
```

Run clang-tidy after configuration (assuming clang-tidy is on PATH):

```sh
cmake --build build/debug --target clang-tidy
```

Alternatively, invoke clang-tidy manually: `clang-tidy src/main.cpp -- -p build/debug`.
