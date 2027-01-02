# AGENTS.md

Guidance for AI coding agents working in the **Mustard** repository — a C++20 offline software framework for HEP experiments and the core library of MACESW. Humans start from [`README.md`](README.md); the branch/PR/review process is in [`CONTRIBUTING.md`](CONTRIBUTING.md), and the normative coding rules are in [`STYLE.md`](STYLE.md). This checkout may sit inside another project (e.g. `MACESW/thirdparty/`), but treat this directory as the repository under work.

This file is the single source of agent instructions for this repository. Do not duplicate it into tool-specific files; if a tool requires its own file (for example `CLAUDE.md`), keep that file a thin pointer to this one. Keep this document portable — see [Maintaining this document](#maintaining-this-document).

## Ground rules (read first)

1. **Ask about every decision branch — never assume.** Whenever the request admits more than one reasonable reading, target, behavior, scope, naming, API shape, dependency, or style outcome, stop and ask the human which one they want. This is the default, not a last resort: state the options you see, recommend one if you have a reason to, and wait for the answer. **Do not worry about asking too many questions** — a wrong assumption costs far more than an extra question. The same holds mid-task: if implementing reveals a second reasonable approach or a decision only the human can arbitrate, pause instead of committing to your own interpretation ("I assumed X" is not an acceptable substitute for having asked). Proceed alone only when the task is unambiguous, mechanical, and local.
2. **Never `git add`, `git commit`, `git push`, or create branches/tags unless the human explicitly asks.** Finish the edit, report it, and stop. Do not stage files "helpfully", and do not use `git rm`, `git mv`, `reset`, `rebase`, or `stash` as a shortcut either.
3. **Stay in scope.** Fix what was asked. Do not reformat, rename, or modernize unrelated code while you are in a file.
4. **Ask before structural changes.** New module/public API, dependency or CMake option changes, file moves, or anything touching more than a couple of files: summarize the plan and get agreement first.
5. **Read [`STYLE.md`](STYLE.md) before writing code; run `clang-format -i` on every file you touch before finishing.** The style guide is long, normative where it applies, and deliberately not sampled in full here. The repo has no format-enforcing CI, so an unformatted file will silently reach a PR.
6. **Never hand-edit generated files** (see [Generated files](#generated-files-do-not-edit)). Edit the source of truth, then regenerate.
7. **Every new file needs the license header** (see [License headers](#license-headers)) and, in headers, `#pragma once`.
8. **Prefer building over guessing.** The library is large; build the narrowest target that proves your change, and do not reconfigure an existing build tree needlessly.
9. **Do scratch work under `tmp/` — keep the workspace clean.** By default, put logs, temporary scripts, test artifacts, and throwaway build trees under the gitignored `tmp/` directory (for example `tmp/build-ci`), and clean them up when finished. Do not leave unrelated files anywhere else in the workspace; only intentional changes to tracked files should remain.
10. **`thirdparty/`, `build*/`, `install/`, and `.cache/` are not source.** They are pre-downloaded dependencies or generated trees. Never edit, add to, or commit them, and never "fix" a build by patching a dependency in place.
11. **Keep this document portable.** When editing `AGENTS.md`, never encode local paths, hostnames, usernames, machine-specific version numbers, or the state of a particular build tree. See [Maintaining this document](#maintaining-this-document).

## Working with subagents

When the work is large — a repository-wide mechanical refactor, a broad audit, a migration touching many similar files, or an independent verification pass — the main agent does not have to handle every detail itself. Coordinating a few subagents for well-scoped, tedious but clear tasks is encouraged: it keeps the main agent's context available for design decisions, integration, and the final review.

Delegation works best when each task is independent and its acceptance criteria are obvious. Give every subagent a self-contained brief: the goal, the exact files or ownership boundary, the relevant constraints from this document, the checks that define done, and an instruction to report rather than guess. Assign disjoint file sets, never let two subagents edit the same file concurrently, and keep all API/design decisions — and anything that needs the human — in the main agent. Treat subagent output as a draft: review the diff, run `clang-format` and the relevant build/tests, and verify every claim before accepting it. Subagents are bound by this AGENTS.md too, including the no-git rule and the scope limit. For a small or local change, do the work directly; the coordination overhead is not worth it.

## Where things live

```
CMakeLists.txt, cmake/   Top-level build (version, options, install/export) + build modules
src/Mustard/             The library — all .h++/.c++/.inl live here (GPL headers)
test/                    MustardTest.c++ is the single binary and registers every subprogram;
                         app/ holds app-level tests, lib/ the reusable helpers (globbed static libs)
tooling/                 test-config.cfg = test sequences (source of truth); generate-test-scripts.py
document/doxygen/        Doxygen config (INPUT = ../../, EXCLUDE pattern skips build dirs)
build/                   Local build tree (gitignored; never commit)
thirdparty/, .cache/     Pre-downloaded dependencies and caches (gitignored; never edit)
tmp/                     Gitignored scratch area for logs and throwaway builds
```

Namespace root is `Mustard::`, mirroring `src/Mustard/` directory names: `Mustard::Math`, `Mustard::Geant4X`, `Mustard::Env`, `Mustard::Execution`, `Mustard::Data`, `Mustard::Detector`, `Mustard::Physics`, `Mustard::Utility`, `Mustard::Simulation`, `Mustard::Parallel`, `Mustard::ROOTX`, `Mustard::CLHEPX`, `Mustard::CLI`, `Mustard::Concept`, `Mustard::IO`, `Mustard::Memory`, `Mustard::Application`, `Mustard::Testing` (tests only).

| Module | Role |
| --- | --- |
| `Application` | `Subprogram` / `SubprogramLauncher` — multi-tool binary dispatch |
| `Env` | Runtime environment and singletons (`BasicEnv`, `MPIEnv`, `Geant4Env`, `MonteCarloEnv`, `MPIMonteCarloEnv`) |
| `Execution` | Executors and dispatchers (sequential, parallel, master/worker, shared memory) |
| `Data` | Data model, containers, RDF-based readers/processors |
| `Detector` | Detector description / construction / messenger layer |
| `Geant4X` | Geant4 extensions — largest module (geometry, generator, physics, stepping, scoring) |
| `Physics` | Event generators, matrix elements, phase space, decays |
| `Math` | Statistics, estimates, distributions, integration, POCA, linear algebra helpers |
| `Utility`, `Memory`, `IO`, `Parallel`, `Concept`, `CLI`, `CLHEPX`, `ROOTX`, `gslx`, `EigenX` | Support utilities and third-party adapters |

## Toolchain and dependencies

- **Language and compilers:** C++20, no compiler extensions (`CMAKE_CXX_EXTENSIONS OFF`); GCC ≥ 13, Clang ≥ 19, IntelLLVM ≥ 2025, MSVC ≥ 19.50 recommended in `CMakeLists.txt` (Mustard's CMake warns for unknown compilers and versions below these minima).
- **Build:** CMake ≥ 3.27 + Ninja (or Make); build type defaults to `Release`.
- **System, no fallback:** ROOT ≥ 6.36 (`Core Imt MathCore Hist Tree ROOTDataFrame ROOTNTuple RIO`), Geant4 ≥ 11.2 (`ui_all` and `gdml`, plus `vis_all` when `MUSTARD_USE_G4VIS` is on), MPI ≥ 4.1.
- **Geant4 static libraries:** When `MUSTARD_USE_STATIC_G4` is on, request the `static` component; if it is unavailable, shared libraries are used.
- **Optional system libraries (auto-detected, silent fallback):** backward-cpp 2.0.0 picks its stack walker (`BACKWARD_UNWINDER`: libunwind → unwind → backtrace on Linux) and its symbolizer (`BACKWARD_SYMBOLIZER`: libdw → libbfd → libdwarf → `backtrace_symbols`) from preference lists, probing each candidate by compiling and linking, so an installed but unusable library is skipped. Only libunwind gives exact stack traces from signal handlers; without libdw/libbfd/libdwarf traces lose file/line. `MUSTARD_USE_LIBUNWIND` (default `ON`) keeps libunwind in the walker list. The configure log prints `-- Backward: stack unwinder = ...` and `-- Backward: stack symbolizer = ...`.
- **CPM source fallback** (cached in `.cache/cpm`): Eigen 5.0 (+ `unsupported`), mp1, muc, fmt 12.2, yaml-cpp 0.9, argparse, envparse, gtl, Microsoft.GSL, backward-cpp, indicators, mimalloc, FFTW.

| Option | Default | Note |
| --- | --- | --- |
| `MUSTARD_BUILD_TESTING` | `ON` if top-level | Builds `MustardTest` |
| `MUSTARD_BUILD_THIRD_PARTY_TESTS` | `OFF` | Builds third-party test suites where supported; yaml-cpp and mp1 tests cannot be enabled as subprojects |
| `MUSTARD_SILENCE_THIRD_PARTY_WARNINGS` | `ON` | Suppresses warnings from CPM-built third-party libraries and treats their headers as system includes |
| `MUSTARD_WERROR` | `OFF` | Treats warnings in Mustard and its tests as errors; **CI sets `ON`** |
| `MUSTARD_FULL_UNITY_BUILD` / `MUSTARD_UNITY_BUILD` | `OFF` / `OFF` | Applies to Mustard and its tests; CI sets `FULL` `ON` (unlimited batch), `UNITY` uses batch size 8 |
| `BUILD_SHARED_LIBS` / `MUSTARD_ENABLE_IPO` | `OFF` / `=BUILD_SHARED_LIBS` | Static by default; IPO is LTO for Release builds of Mustard and its tests |
| `CMAKE_INSTALL_PREFIX` | `<repo>/install` | Override explicitly when needed |

Other options (`MUSTARD_USE_FFTW`, `MUSTARD_USE_MIMALLOC`, `MUSTARD_USE_G4VIS`, `MUSTARD_USE_LIBUNWIND`, `MUSTARD_USE_STATIC_G4`, `MUSTARD_SIGNAL_HANDLER`, warning-level and MSVC runtime flags) are declared with their defaults in `CMakeLists.txt`.

## Building

A normal configure/build is:

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DMUSTARD_BUILD_TESTING=ON
ninja -C build                                     # whole project
ninja -C build Mustard                             # library only
ninja -C build MustardTesting MustardTestingApp MustardTest
```

The directory name `build` is a convention; any build directory works. Use a throwaway tree under `tmp/` (for example `tmp/build-ci`) when you need a different configuration.

- Sources are globbed (`file(GLOB_RECURSE ...)` in `src/CMakeLists.txt` and `test/{app,lib}/CMakeLists.txt`), so a **new `.c++` file needs a re-configure** before `ninja` sees it.
- The configure/build process writes generated files and caches into the source tree (for example `src/Mustard/Version.inl`, `tooling/run-tests.sh`, `cmake/CPM.cmake`, `cmake/FindFFTW.cmake`, and `.cache/cpm`), so the source checkout must be writable.
- Builds are heavy (ROOT/Geant4/Eigen in the include graph): build narrow targets rather than everything, and never run two builds on the same tree concurrently.
- The default `MUSTARD_WERROR=OFF` + `MUSTARD_UNITY_BUILD=OFF` hides the two most common CI failures: new warnings and unity-build collisions between anonymous-namespace symbols. CI adds `-DMUSTARD_FULL_UNITY_BUILD=ON -DMUSTARD_WERROR=ON`, runs 4 build jobs (GCC/Clang × MPICH/OpenMPI) plus one test job per sequence, and can be reproduced with a throwaway `tmp/build-ci` tree.
- Never modify or commit `build/`, `install/`, `.cache/`. `tmp/` is a gitignored scratch area for logs and drafts (see ground rule 9) — fine to write, never to commit.

## Testing

Tests are **not** GoogleTest, and there is **no CTest integration**. The pattern:

- One test per directory: `test/app/Mustard/Testing/<TestName>/<TestName>.h++` + `.c++`, deriving from `Mustard::Application::Subprogram` and implementing `auto Main(int argc, char* argv[]) const -> int override`. The constructor passes the CLI-visible name and a description:
  ```cpp
  TestSingleton::TestSingleton() :
      Subprogram{"TestSingleton", "Test Mustard::Env::Singleton."} {}
  ```
- Registration is manual in `test/MustardTest.c++`: `launcher.AddSubprogram<TestName>();`.
- A test needing a runtime environment constructs it in `Main`, e.g. `Mustard::CLI::BasicCLI<> cli; Mustard::Env::MPIEnv env{argc, argv, cli};`.
- Run from the directory the test writes into — several produce ROOT files in the cwd: `cd build/test && ./MustardTest TestSingleton`; for a whole sequence, `bash run-tests.sh` there.
- MPI-parallel tests go through `tooling/parexec.sh`: `parexec [--use-hwthreads] ./MustardTest <TestName>` (wraps `mpiexec`, physical cores by default).
- `tooling/run-tests.sh` is generated and expects `parexec.sh` in the working directory; the build copies both into `build/test/`.

### Adding a test end to end

1. Create `test/app/Mustard/Testing/<TestName>/<TestName>.h++` and `.c++` with license headers, deriving from `Application::Subprogram`.
2. Register it in `test/MustardTest.c++` (include + `launcher.AddSubprogram<<TestName>>();`).
3. Append the sequence to `tooling/test-config.cfg` — one line per sequence, steps joined with `->` and prefixed by `seqexec` or `parexec`, e.g. `seqexec TestFoo -> parexec TestFoo`.
4. Regenerate (`python3 tooling/generate-test-scripts.py`, or `ninja -C build GenerateTestScripts`), re-configure so the new sources are globbed, then build and run the test sequentially and, if MPI-capable, through `parexec`.

Reusable helpers for data-model/statistics tests live in `test/lib/Mustard/Testing/` (linked into `MustardTesting`); app-level tests live in `test/app/` (`MustardTestingApp`).

## Generated files (do not edit)

| File | Source of truth |
| --- | --- |
| `.github/workflows/build-and-test-amd64-gnu-linux.yml` | `tooling/test-config.cfg` → `tooling/generate-test-scripts.py` |
| `tooling/run-tests.sh` | same generator |
| `src/Mustard/Version.inl` | `src/Mustard/Version.inl.in` + version variables in `CMakeLists.txt` (`configure_file`) |
| `cmake/CPM.cmake`, `cmake/FindFFTW.cmake` | downloaded by `cmake/MustardLookForPackages.cmake` (gitignored) |

Editing a generated file is always wrong: the next configure/build overwrites it, and the CI workflow would diverge from `test-config.cfg`. Change the generator or the config instead.

## Coding conventions (the parts agents get wrong)

Normative document: [`STYLE.md`](STYLE.md). Formatting is enforced by `.clang-format` (LLVM base, 4 spaces, `ColumnLimit: 0`, `BreakBeforeBraces: Attach`, `PointerAlignment: Left`, `PackConstructorInitializers: Never`, custom `IncludeCategories`); run `clang-format -i <file>`.

- **This repository's style first:** never copy a third-party dependency's style into Mustard code; follow [`STYLE.md`](STYLE.md).
- **Extensions:** `.h++` headers, `.c++` sources, `.inl` template/inline implementations. Never `.hpp`/`.hh`/`.cpp`/`.cc`.
- **File layout:** copyright header → `#pragma once` (headers) → includes (project headers, third-party, standard library last, sorted case-sensitively per `.clang-format`) → namespace → forward declarations → code. **`.inl` files must not `#include` anything.**
- **CMake variables:** CMake variable names are case-sensitive. Use `MUSTARD_UPPER_SNAKE_CASE` for options, cache variables, project metadata and requirements, variables shared across files/directories, and exported/installed interfaces; use `mustard_snake_case` for temporary or helper variables local to one CMake file.
- **Naming:** `PascalCase` for namespaces, types, and *all* functions and methods (getters/setters included: `Name()`, not `GetName()`). Locals/constants `camelCase`; non-static members `f` + `PascalCase`; static members `fg` + `PascalCase`. No underscores except structured-binding placeholders (`_1`, `_2`). Booleans/flags take an adjective whenever possible; avoid leading `Is`/`Has`/`Can` prefixes, while `Has`/`Is` in the middle is acceptable when no clearer name exists (e.g. `ProjectileHasCrossSection`). Prefer non-plural names (`XyzList`, `XyzSet`); plural forms are allowed when clear and unambiguous, and `Ts`/`ADescriptions`-style `s` marks a template parameter pack.
- **Functions:** always `auto` with a trailing return type (`auto F() -> void`, `auto F() const -> int`); use `[[noreturn]]` where appropriate. Use `[[likely]]`/`[[unlikely]]` only for branches with known, strongly asymmetric likelihood; omit `[[unlikely]]` only for branches that unconditionally throw or end in an explicitly `[[noreturn]]` call (only the fatal-severity overloads of `Geant4X::Exception` and `Geant4X::MasterException`, for `FatalException` and `FatalErrorInArgument`, are `[[noreturn]]`; the runtime-severity overloads and `G4Exception` are not, even for fatal severities). Do not use `[[nodiscard]]` by default: add it only when discarding the return value would clearly be an API misuse (for example, a value-returning `Pop`).
- **Initialization:** use brace initialization `{}` for base classes, members, and locals; use parentheses only when braces cannot select the intended constructor (for example to bypass a `std::initializer_list` overload) or when `{}` causes `clang-format` to produce clearly wrong formatting (for example, a very short initializer forced onto its own line), and never use `=` in a constructor initializer list. Initialize base classes before members, initialize every member in the constructor initializer list in declaration order, and reserve in-class initializers for `constexpr` member constants. Prefer delegating constructors and `std::move()` for movable constructor parameters. For locals, use `auto` with `{}` when the initializer determines the type; write the explicit type (`T var{...}`) whenever the type is already known, including zero-initialization, and never repeat it as `auto var{T{...}}`; keep the variable and initializer on one line (for lambdas, keep the name and initializer on one line and wrap the body); and mark locals `const` when they are not modified after initialization. When the expected type is already known from context (function argument, assignment, return, or container element), initialize directly with a braced-init-list and omit the type; write the type only when the context does not supply it.
- **Namespaces:** one-line nested definitions (`namespace Mustard::Geant4X::inline Generator {`) with the closing comment; `inline` namespaces for organization/versioning. Never `using namespace` in a header; keep `using` at implementation or function scope. An anonymous namespace is **not** a unity-build isolation boundary: files merged into one unity translation unit share its unnamed namespace, so do not rely on anonymity to avoid name collisions among production helpers/constants/objects; keep their names unique or group related helpers in a nested named namespace. Test-only free functions and helper types belong in a named namespace nested inside the anonymous namespace (for example `namespace { namespace TestFooSection { ... } }`), or in a test class's private static members.
- **Never qualify a name with an `inline` namespace** (`Utility`, `Math`, `IO`, `Execution`, `Memory`, `Physics`, the sub-namespaces of `Geant4X`, …): members belong to the enclosing namespace, so write `RandomEngineInstaller`, `Random::Uniform<double>`, not `Utility::RandomEngineInstaller`, `Math::Random::Uniform<double>`. Qualify only to disambiguate a nearer namespace that hides the name, e.g. `Math::Random::X` inside `Mustard::CLHEPX::Random`. See [`STYLE.md`](STYLE.md) → Namespace Conventions → Qualification.
- **Classes:** declaration order is nested types → constructors → destructor → member functions → protected members → private members; member variables/constants come last, in `private`/`protected`, and member ordering stays logical (group related functions and data, order by relationship rather than type). Do not write special members you don't need. Do not overuse `final`: use it only when required by a framework (e.g. CRTP) or when preventing derivation is a deliberate design requirement.
- **Member definitions:** define member functions in `.c++` and `.inl` files in the same order as they are declared in the class; keep both the declaration order and the definition order logical.
- **Members over globals:** environment access goes through `Mustard::Env` singletons (e.g. `MPIEnv::Instance()`), not ad-hoc statics.
- **Avoid globals:** do not declare namespace-scope variables or constants, including anonymous-namespace/internal-linkage ones; unity build makes them shared. Prefer function-local `constexpr`, local lambdas, or private `static constexpr` class members. Use a global only when no local/class form is possible, and document why.
- **Avoid free functions:** a source-file-local, anonymous-namespace, or internal-linkage free function is still visible under unity build. Prefer a local lambda, a private static member function, or a named helper in an appropriate namespace. Test-only helper free functions go in a named namespace nested inside the anonymous namespace (for example `namespace { namespace TestFooSection { ... } }`) or a test class's private static members. Use a free function only when none of those fits.
- **Separate data from functions:** put a `private:` or `protected:` line between the class member-function group and the member-data group even when both groups have the same access; the access label marks the data boundary rather than changing access.
- **Aggregate structs:** a simple public data-only struct (for example `TableCounts`) uses camelCase data members without the `f` prefix; reserve `f`/`fg` for non-public class members and static class members.
- **Bit flags:** an `enum struct` used as a bit mask has an underlying type of at least `std::uint16_t`; convert with `muc::to_underlying()` instead of spelling the underlying type in every cast.
- **American English:** use American spelling in code, comments, messages and docs (`behavior`, `normalization`, `serialization`, `labeled`, `center`, ...), not British spelling.
- **Plain wording:** name Geant4 defaults `Geant4` or `G4` (not `stock`), and write `check`/`verify` for validation (not `audit` as a generic label).
- **Conversions and ownership:** C++-style casts only; prefer `static_cast`, avoid `reinterpret_cast` (`std::bit_cast` instead) and `const_cast`. Smart pointers (`std::unique_ptr`, `std::shared_ptr`, `Mustard::Arc`) for ownership, `gsl::not_null` for non-nullable pointers, references when ownership is not transferred.
- **Strings:** `G4String` can be direct-initialized from `std::string_view`; write `G4String{view}` rather than `G4String{std::string{view}}` when direct construction is valid.
- **Modern C++20:** concepts/`requires` for template constraints, structured bindings.
- **Pointers and ranges:** avoid `auto*`; use an explicit pointer type or `auto` where appropriate. Use `auto&&` in range-based `for`; for read-only traversal, apply `std::as_const` to the range instead of declaring the element `const auto&`.
- **Container sizes:** use `ssize` (or `std::ssize` when ADL is not available) for size comparisons and indexed loops instead of `static_cast<std::size_t>` or `.size()`; prefer `int` or `gsl::index` counters unless `std::size_t` has a clear reason.
- **Errors:** use the existing reporting facilities instead of inventing another style: `Throw<exception_type>()` for exceptions, `(Master)PrintInfo`/`PrintWarning`/`PrintError` for diagnostics, and GSL `Expects`/`Ensures` for preconditions and postconditions. Geant4 extensions report through `Geant4X::Exception`/`MasterException`; see the next bullet. Follow [`STYLE.md`](STYLE.md) → Error Handling for message and assertion conventions.
- **G4Exception:** Geant4 extensions use `Geant4X::Exception<Severity>` (or `MasterException<Severity>` when the report should be issued only by the master process); do not use `G4Exception` in ordinary Mustard code. The fatal-severity overloads of `Geant4X::Exception` and `Geant4X::MasterException` (`FatalException` and `FatalErrorInArgument`) are `[[noreturn]]`: they flush output, restore the default `SIGABRT` disposition, report through `G4Exception`, and terminate by `SIGABRT`, avoiding the configured SIGABRT stack-trace handler; `MasterException` reports only on the master process, and each calling process terminates. Every rank must call a fatal `MasterException` for all processes to terminate. Do not write fallthrough returns, null checks, or other guards that assume they can return. The runtime-severity overloads are not declared `[[noreturn]]` because non-fatal severities return; a fatal severity passed at runtime follows the same terminating path. [`STYLE.md`](STYLE.md) → Logging and Errors covers exception codes, severity, and message conventions.
- **Exceptions (throw):** Mustard is offline software, not an online service; an uncaught exception that terminates the run with a message is acceptable. Catch an exception only where it can be resolved locally; otherwise do not catch it. See [`STYLE.md`](STYLE.md) → Error Handling for details.

## License headers

All source files — including tests and tooling's C++ — start with this exact header (no year change, no extra blank line before `#pragma once`):

```cpp
// -*- C++ -*-
//
// Copyright (C) 2020-2026  Shihan Zhao and contributors
//
// This file is part of Mustard, an offline software framework for HEP experiments.
//
// Mustard is free software: you can redistribute it and/or modify it under the
// terms of the GNU General Public License as published by the Free Software
// Foundation, either version 3 of the License, or (at your option) any later
// version.
//
// Mustard is distributed in the hope that it will be useful, but WITHOUT ANY
// WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
// A PARTICULAR PURPOSE. See the GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License along with
// Mustard. If not, see <https://www.gnu.org/licenses/>.

```

The project is **GPL-3.0-or-later** (`COPYING`). Do not paste code from incompatibly licensed sources; if an algorithm follows a paper or another library, say so in a comment.

## Before you hand work back

- [ ] `clang-format -i` run on every file you touched.
- [ ] Narrowest relevant build passes (`ninja -C build Mustard`, or the `MustardTest` targets), with no new warnings.
- [ ] Affected test(s) run — sequentially and, for MPI-capable ones, through `parexec`.
- [ ] New test wired up end to end (registration + `test-config.cfg` + regenerated scripts), or a new `.c++` picked up by a re-configure.
- [ ] Generated files untouched; no stray `build/`, `install/`, `.cache/`, `tmp/` contents or `*.root` artifacts staged.
- [ ] If `AGENTS.md` itself changed, the portability rules in [Maintaining this document](#maintaining-this-document) were checked.
- [ ] Report says what changed, which commands ran, and what the results were — with no git operations performed.

## Maintaining this document

`AGENTS.md` is the canonical agent instruction for Mustard. Tool-specific files are thin pointers or absent; do not add a second copy of these rules.

**Do not couple this document to the local environment.** When updating it:

- Use paths relative to the repository root. Never write absolute host paths, usernames, hostnames, or machine-specific mount points.
- State **minimum supported** versions and requirements, not the versions installed on the machine where you are editing. Write "ROOT ≥ 6.36 must be discoverable", not a concrete installation directory and version.
- Do not describe a particular build tree as ready, configured, or reusable. If a build tree matters, refer to it generically (`<build-dir>`, `build/` as a convention) and say what must be true of it.
- Do not encode dates, branch names, current migration status, temporary workarounds, or "right now the tree is ..." state. Put transient notes under `tmp/` instead.
- Prefer commands and layouts that work on any supported machine. If a fact is inherently machine-dependent, phrase it as a requirement or a placeholder, not as an observation.
- Verify every technical claim against tracked files — `CMakeLists.txt`, `cmake/`, `src/`, `test/`, `tooling/`, `.github/workflows/`, `STYLE.md`, `CONTRIBUTING.md` — not against your shell history or the local build tree.

Changing this document's structure or normative rules is itself a structural change: ask first, keep the headings stable so existing links and agent references keep working, and re-read the affected sections when the build, test, or dependency layout changes.
