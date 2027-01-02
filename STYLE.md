# Mustard C++ Coding Style Guide

This guide establishes consistent C++ coding standards for Mustard, emphasizing best practices, readability, and maintainability across the codebase.

This guide focuses on aspects that `.clang-format` doesn't or cannot handle, including structural and organizational aspects.

## Table of Contents
- [Mustard C++ Coding Style Guide](#mustard-c-coding-style-guide)
  - [Table of Contents](#table-of-contents)
  - [Important Notice](#important-notice)
  - [Common Principles](#common-principles)
  - [File Organization and Structure](#file-organization-and-structure)
    - [File Extensions](#file-extensions)
    - [File Headers and Copyright](#file-headers-and-copyright)
    - [Header Guards and Structure](#header-guards-and-structure)
  - [Formatting Conventions](#formatting-conventions)
    - [Indentation](#indentation)
    - [Empty Lines](#empty-lines)
    - [Spaces](#spaces)
    - [Preprocessor Directives](#preprocessor-directives)
    - [Initializations](#initializations)
    - [Concept](#concept)
  - [Naming Conventions](#naming-conventions)
    - [General Rules](#general-rules)
    - [Constants and Variables](#constants-and-variables)
    - [Classes and Types](#classes-and-types)
    - [Functions](#functions)
    - [Namespaces](#namespaces)
  - [Namespace Conventions](#namespace-conventions)
    - [Declaration](#declaration)
    - [Qualification](#qualification)
    - [Using Directives](#using-directives)
    - [Anonymous Namespaces](#anonymous-namespaces)
  - [Class Structure](#class-structure)
    - [General Rules](#general-rules-1)
    - [Typical Declaration Order](#typical-declaration-order)
    - [Member Function Definitions](#member-function-definitions)
    - [Example Class Structure](#example-class-structure)
    - [Inheritance](#inheritance)
  - [Constant and Variable Declaration](#constant-and-variable-declaration)
    - [Const Correctness](#const-correctness)
    - [Auto Keyword](#auto-keyword)
    - [Reference Qualifiers](#reference-qualifiers)
    - [Pointer](#pointer)
    - [Attribute and Specifier Ordering](#attribute-and-specifier-ordering)
  - [Member Constant and Variable Declaration](#member-constant-and-variable-declaration)
    - [Declaration Order](#declaration-order)
    - [Comments](#comments)
  - [Function Declaration](#function-declaration)
    - [Parameters](#parameters)
    - [Template](#template)
    - [Return Type Syntax](#return-type-syntax)
    - [Attribute and Specifier Ordering](#attribute-and-specifier-ordering-1)
    - [Trailing Keywords Ordering](#trailing-keywords-ordering)
  - [The `main` Function](#the-main-function)
    - [Function Signature](#function-signature)
    - [Return Value](#return-value)
  - [Member Function Declaration](#member-function-declaration)
    - [Return Type Syntax](#return-type-syntax-1)
    - [Const Correctness](#const-correctness-1)
    - [Virtual Functions and Override](#virtual-functions-and-override)
  - [Enumeration](#enumeration)
    - [Use scoped enumeration](#use-scoped-enumeration)
  - [Initialization](#initialization)
    - [Brace Initialization](#brace-initialization)
    - [Base Class Initialization](#base-class-initialization)
    - [Member Initialization](#member-initialization)
    - [Delegating Constructors](#delegating-constructors)
    - [Move Semantics in Initialization](#move-semantics-in-initialization)
    - [Local Variable Initialization](#local-variable-initialization)
  - [Type Conversions](#type-conversions)
    - [General Rules](#general-rules-2)
    - [Casting Rules](#casting-rules)
  - [Modern C++ Features](#modern-c-features)
    - [Concepts and Requires Clauses](#concepts-and-requires-clauses)
    - [Auto Return Types](#auto-return-types)
    - [Range-based For Loops and Structured Bindings](#range-based-for-loops-and-structured-bindings)
    - [Smart Pointers and Memory Management](#smart-pointers-and-memory-management)
  - [Constructor/Destructor Patterns](#constructordestructor-patterns)
    - [Default/Delete Special Members](#defaultdelete-special-members)
    - [Singleton Pattern](#singleton-pattern)
  - [Template Programming](#template-programming)
    - [Template Declaration](#template-declaration)
    - [Template Specialization](#template-specialization)
    - [Explicit Template Instantiation](#explicit-template-instantiation)
  - [Type Aliases and Nested Classes](#type-aliases-and-nested-classes)
    - [Type Aliases Placement](#type-aliases-placement)
    - [Nested Classes](#nested-classes)
  - [Operator Overloading](#operator-overloading)
    - [Comparison Operators](#comparison-operators)
    - [Conversion Operators](#conversion-operators)
    - [Dereference and Arrow Operators](#dereference-and-arrow-operators)
    - [Subscript Operators](#subscript-operators)
  - [Comments and Documentation](#comments-and-documentation)
    - [Documentation](#documentation)
    - [Implementation Comments](#implementation-comments)
  - [Error Handling](#error-handling)
    - [Exceptions](#exceptions)
    - [Assertions](#assertions)
  - [Constexpr](#constexpr)
    - [Constexpr Functions](#constexpr-functions)
    - [Constexpr Variables](#constexpr-variables)
  - [Miscellaneous Conventions](#miscellaneous-conventions)
    - [Free Functions](#free-functions)
    - [Logging and Errors](#logging-and-errors)
    - [Lambda Expressions](#lambda-expressions)
    - [Literals](#literals)
    - [String Formatting](#string-formatting)
  - [Macros](#macros)
  - [Forward Declarations](#forward-declarations)
  - [Friend Declarations](#friend-declarations)
  - [Summary Checklist](#summary-checklist)
    - [Tooling](#tooling)
    - [File Organization](#file-organization)
    - [Formatting](#formatting)
    - [Naming Conventions](#naming-conventions-1)
    - [Class Design](#class-design)
    - [Enumeration](#enumeration-1)
    - [Initialization](#initialization-1)
    - [Functions](#functions-1)
    - [Type Conversions](#type-conversions-1)
    - [Modern C++ Features](#modern-c-features-1)
    - [Templates](#templates)
    - [Namespaces](#namespaces-1)
    - [Documentation and Comments](#documentation-and-comments)
    - [Error Handling](#error-handling-1)
    - [Best Practices](#best-practices)
    - [Code Review Focus Areas](#code-review-focus-areas)
  - [Maintainer](#maintainer)

## Important Notice
- **Not Comprehensive**: This document captures most of — but not all coding styles and conventions, and should not be considered complete. This is not a technical specification. Even if a code fully complies with this guideline, its quality may still be poor. The hope of this written guidelines is that all developers are aware of, and adhere to the principles implied by these rules.
- **Reality Over Rules**: Practical considerations and technical constraints may override style guidelines. Always prioritize readability, maintainability, and team consensus over rigid adherence.
- **Living Document**: This guide evolves with the codebase — expect exceptions and context-dependent variations.
- **Contribute to It**: We encourage developers to contribute to this document.

## Common Principles
- Follow the principle of least surprise.
- When in doubt, match the surrounding style.
- Run `clang-format` every time before saving or committing code.
- Code reviews are the final arbiter of style disputes.

## File Organization and Structure

### File Extensions
- **Header Files**: Use `.h++` extension for all C++ headers (not `.hpp`, `.hh`, or `.h`)
- **Source Files**: Use `.c++` extension for implementation files (not `.cpp`, `.cc`, or `.cxx`)
- **Template Implementation**: Use `.inl` extension for template and inline function implementations

### File Headers and Copyright
All files must begin with a standard copyright header:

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

### Header Guards and Structure
- Use `#pragma once` instead of traditional include guards
- File structure order:
  1. Copyright header
  2. `#pragma once` (for headers)
  3. System includes
  4. Third-party library includes
  5. Project includes (using full paths relative to source root)
  6. Namespace declarations
  7. Forward declarations (if needed)
  8. Code
- No `#include` in `.inl` files

```cpp
// -*- C++ -*-
//
// Copyright (C) ...
// ...

#pragma once

#include "Mustard/Geant4X/Generator/DataReader.h++"     // Project headers first
#include "External/YAML/include/yaml-cpp/yaml.h"        // External library headers

#include <vector>        // Standard library last
#include <string>
#include <memory>

// Forward declarations (if needed)
class ForwardDeclaration;

// Forward declarations (if needed)
namespace SomeNamespace {
class FwdDeclaration;
} // namespace SomeNamespace

namespace MACE::Detector::Definition {

// Forward declarations (if needed)
class ForwardDecl;

// class or function definitions

} // namespace MACE::Detector::Definition
```

## Formatting Conventions

### Indentation
- Use **4 spaces** for indentation (no tabs)
- Use **K&R style** braces (brace on the same line)
- No hard limit on maximum line length, but recommend 240 characters or less

### Empty Lines
- Add an empty line:
  - After namespace opening and before closing braces
  - Between function bodies, class bodies, and namespaces
  - Between different member access control group in class
  - Between non-static member group and static member group
  - Before the end of file
- **No** empty line:
  - After class, function, and branch opening braces
  - Before class, function, and branch closing braces

```cpp
namespace MyNamespace1 {

struct MyStruct {
    int fMyVariable;
};

class MyClass {
public:
    void MyFunction(bool condition) {
        if (condition) {
            /* ... */
        } else {
            /* ... */
        }
    }

private:
    int fMyVariable;
};

} // namespace MyNamespace1

namespace MyNamespace2 {

auto MyFunction1(int a, int b) -> auto {
    return a + b;
}

auto MyFunction2(double x) -> auto {
    return x * x;
}

} // namespace MyNamespace2

```

### Spaces
- Use spaces around binary operators (`+`, `-`, `*`, `/`, `=`, `==`, `!=`, `&&`, etc.)
- No space between function name and opening parenthesis
- Space after control statement keywords (`if`, `for`, `while`)

### Preprocessor Directives
- Follow this repository's style, **not** the style of a third-party dependency
- Test feature macros with `#if defined X`; never write `#if defined(X)`
- Indent directives that are nested in preprocessor conditionals after the `#` (one level is 4 spaces, matching `.clang-format`'s `IndentPPDirectives: AfterHash`)

```cpp
// √ Good
#if defined __clang__
#    define MUSTARD_ALWAYS_INLINE [[clang::always_inline]] inline
#elif defined __GNUC__
#    define MUSTARD_ALWAYS_INLINE [[gnu::always_inline]] inline
#endif

// × bad
#if defined(__GNUC__)
#define MUSTARD_ALWAYS_INLINE [[gnu::always_inline]] inline
#endif
```

### Initializations
- Variable and initializer in the same line if possible
- Always place Lambda name and initializer in the same line, wrap Lambda body
- When the expected type is already known from context (function argument, assignment, return, or container element), use a braced-init-list directly and omit the type; write the type only when the context does not supply it
```cpp
const std::string detectorName{"detector"};
const auto eta{std::sqrt(x + epsilon)};

// √ Good: the known type supplies the braced-init-list
generator(Env::RandomEngine(), {parentMass, {}});
values = {1, 2};
return {1, 2};

// × Bad: redundant type where the context already provides it
generator(Env::RandomEngine(), VectorLor{parentMass, {}});
values = std::vector<int>{1, 2};
return std::vector<int>{1, 2};

// √ Good
constexpr auto CompareTrackID{[](const auto& hit1, const auto& hit2) {
    return F<"TrkID">(*hit1) < F<"TrkID">(*hit2);
}};
// × Bad
constexpr auto CompareTrackID{
    [](const auto& hit1, const auto& hit2) {
        return F<"TrkID">(*hit1) < F<"TrkID">(*hit2);
    }};
```

### Concept
- No wrapping after `=`
```cpp
template<typename M1, typename M2>
concept SubModel = requires {
    /* ... */
};

template<typename T, typename M>
concept SubTuple = TupleLike<T> and SubModel<typename T::Model, M>;
```

## Naming Conventions

### General Rules
- Use `camelCase` or `PascalCase` and add prefix depending on context
- Plural form
  - Prefer non-plural names; name a collection with a precise noun such as `XyzList` or `XyzSet` when that describes it better
  - Plural names with `s` or `es` suffixes are allowed when they remain clear and unambiguous, but non-plural naming is still preferred
  - Special plural forms like `Momenta` are allowed
  - `s` or `es` in a template parameter means a template parameter pack
- Never use underscore `_`, excepts for placeholders in structural bindings e.g. `_1`, `_2`
- Use plain, precise wording in new code, comments, messages, and documentation: name Geant4 defaults `Geant4` or `G4` (not `stock`), and write `check` or `verify` for validation (not `audit` as a generic label)

### Constants and Variables
- Avoid namespace-scope variables and constants, including anonymous-namespace/internal-linkage ones. Unity build makes them shared across translation units; prefer function-local `constexpr`, a local lambda, or a private `static constexpr` class member. Use a global only when no local/class form is possible, and document why.
- **Local constants or variables**: `camelCase`: e.g. `eventCount`, `detectorName`
- **Non-static Member constants or variables**: Prefix with `f` + `PascalCase`: e.g. `fEventCount`, `fDetectorName`
- **Static member constants or variables**: Prefix with `fg` + `PascalCase`: e.g. `fgInstanceSet`
- Boolean flags directly use adjective whenever possible. Avoid identifiers that **begin** with `Is`, `Has`, `Can`, or similar (for example, `IsEnabled`, `HasHits`, `CanRun`). Only the leading prefix is restricted: `Has` or `Is` in the middle is acceptable when no clearer adjective-based name exists, e.g. `ProjectileHasCrossSection`

```cpp
constexpr auto defaultMacro{/* ... */};
const auto outputPath{/* ... */};

class Example {
private:
    std::string fName;
    double fPressure;

    static std::set<DescriptionBase*> fgInstanceSet;
    static constexpr auto fgLearningRatePower{-0.3};
};
```

### Classes and Types
- **`PascalCase` for classes, structs, enums, type aliases, and concepts**
- **Template Parameters**: 
  - **Single uppercase letter**: e.g. `typename A`, or
  - **Prefix with `A` + `PascalCase`**: `typename ADerived`, `int ABitWidth`
- **Template Parameter Pack**: 
  - **Single uppercase letter suffix in plural form**: e.g. `typename Ts`, or
  - **Prefix with `A` + `PascalCase` in plural form**: `typename ADescriptions`, `muc::ceta_string AOptions`

```cpp
class DescriptionBase;

struct VertexInfo;

enum class Status { 
    Ok,
    Error,
    Pending 
};

using EventID = int;

template<typename ADerived>
class DescriptionBase {
    /* ... */ 
};

template<int ABitWidth>
class Statistic;
```

### Functions
- **`PascalCase` for all functions**
- Prefer descriptive verb-based names: `Calculate`, `Process`, `Initialize`, `Update`
- For getters/setters, use property name **without** `Get`/`Set` prefix
- Boolean queries directly use adjective whenever possible (should **not** start with `Is`, `Has`, `Can`, or similar); the same prefix-only rule applies, so `Has` or `Is` in the middle is acceptable when no clearer name exists

```cpp
auto CalculateMomentum() -> double;

auto Name() const -> auto { return fName; }           // getter
auto Name(std::string val) -> void { fName = val; }   // setter
```

### Namespaces
- **`PascalCase` for all namespaces**, excepts
  - `namespace impl` for implementation detail, or
  - `namespace impl1`, `namespace impl2` and so on if there are name conflicts
    - When names conflict (typically through inline namespaces), suffix **all** of them -- never mix a suffixed one with the unsuffixed `impl` -- and number them in the alphabetical order of the namespace that encloses `impl`; e.g. `Mustard::Data::impl1`, `Mustard::Data::Object::impl2`, `Mustard::Data::Processing::impl3`

```cpp
namespace MACE::Detector::Definition {

/* ... */

} // namespace MACE::Detector::Definition

namespace Mustard::inline Reconstruction::MMSTracking::inline Finder {

namespace impl {

/* ... */

} // namespace impl

/* ... */

} // namespace Mustard::inline Reconstruction::MMSTracking::inline Finder
```

## Namespace Conventions

### Declaration
- Multi-level namespaces use nested namespace definition or nested inline namespace definition, i.e. definition on one line with `::` syntax
- Use `inline` namespaces for organizing or versioning
- Always add closing comments

```cpp
namespace MACE::Detector::Definition {

/* ... */

} // namespace MACE::Detector::Definition

namespace Mustard::inline Reconstruction::MMSTracking::inline Finder {

/* ... */

} // namespace Mustard::inline Reconstruction::MMSTracking::inline Finder
```

### Qualification
- **Never qualify a name with an `inline` namespace**: an inline namespace is transparent, its members belong to the enclosing namespace, so name them from there and keep the shortest path that reaches the name
- Qualify only to disambiguate, that is, when a nearer namespace hides the name

```cpp
namespace Mustard::inline Utility {

// √ Good: Utility is inline, so its members are reachable directly
auto MakeEngine() -> Random::AnyEngine;                 // Mustard::Math::Random, Math is inline
class RandomEngineInstaller : public NoncopyableBase {  // Mustard::Utility::NoncopyableBase
    /* ... */
};

// × Bad: redundant qualifications of inline namespaces
auto MakeEngine() -> Math::Random::AnyEngine;
class RandomEngineInstaller : public Utility::NoncopyableBase {
    /* ... */
};

} // namespace Mustard::inline Utility

namespace Mustard::CLHEPX::Random {

// √ Good: CLHEPX::Random hides Math::Random, so the qualification is needed here
using Xoshiro256StarStar = AsHepRandomEngine<Math::Random::Xoshiro256StarStar>;

} // namespace Mustard::CLHEPX::Random
```

### Using Directives
- **Never use `using namespace` in header files**
- Limit `using` declarations to implementation files or function scope

### Anonymous Namespaces
- Only use for introducing **internal linkage** (**do not use** when there should be or possibly should be external linkage):
- When used in conjunction with `namespace impl`, place `namespace impl` outside the anonymous namespace

```cpp
namespace Mustard::Geant4X::inline Generator {

class Class2 {
    /* ... */
};

namespace {

class Class1 {
    /* ... */
};

} // namespace

namespace impl {
namespace {

class Class1 {
    /* ... */
};

} // namespace
} // namespace impl

} // namespace Mustard::Geant4X::inline Generator
```

## Class Structure

### General Rules
- Declare all member functions before any member variables
- Put a `private:` or `protected:` line between the member-function group and the member-data group even when both groups have the same access; the access label marks the data boundary rather than changing access
- A simple public data-only struct uses camelCase data members without the `f` prefix; the `f`/`fg` prefix is for non-public class members and static class members
- A bit-mask `enum struct` uses an underlying type of at least `std::uint16_t`; convert through `muc::to_underlying()` instead of repeating the underlying type
- Use American English in identifiers, comments, messages and documentation
- Declare all member variables before any member constants
- Declare all member constants and variables in the `protected` or `private` section at the end of the class
- Group related functions together
- Group related constants or variables together
- Order members by logical relationship, not by type
- Consider cache locality for frequently accessed members variables
- Do not overuse `final`: mark a class `final` only when a framework requires it (e.g., CRTP) or when preventing derivation is a deliberate design requirement

### Typical Declaration Order
1. Type aliases and nested types
2. Constructors (can be private or protected)
3. Destructor (can be private or protected)
4. Member functions
5. Protected type aliases nested types
6. Protected member functions
7. Protected member variables
8. Private type aliases nested types
9.  Private member functions
10. Private member variables

### Member Function Definitions
- Define a member function inside the class body only if its definition is a single line, e.g. a simple getter or setter
- Define any longer member function in the corresponding `.inl` (for templates) or `.c++` (otherwise) file, unless the class is local or there is another special reason
- **Define member functions in the same order as they are declared in the class**, in both `.c++` and `.inl` files; keep the declaration order logical so the class and its implementation read consistently

### Example Class Structure
```cpp
class [[some_attribute]] FinderBase {
public:
    using Hit = AHit;
    using Track = ATrack;

public:
    FinderBase();
    FinderBase(std::string name);

protected:
    ~FinderBase();

public:
    auto MinNHit() const -> auto { return fMinNHit; }
    auto MinNHit(int n) -> void { fMinNHit = n; }

protected:
    template<std::indirectly_readable AHitPointer>
    struct Result {
        /* ... */
    };

protected:
    template<std::indirectly_readable AHitPointer>
    static auto GoodHitData(const std::vector<AHitPointer>& hitData) -> bool;

private:
    int fMinNHit;
    std::string fName;
};
```

### Inheritance
- Place single base class on the same line
```cpp
class Accelerator final : public Mustard::Detector::Definition::DefinitionBase {
    /* ... */
};
```
- Place multiple base classes on the different line successively
```cpp
class Geant4Env : virtual public MPIMonteCarloEnv,
                  public PassiveSingleton<Geant4Env> {
    /* ... */
};
```

## Constant and Variable Declaration

### Const Correctness
- **Use `const` for all local variables that will not be modified after initialization**
- Use `const T&` for read-only, heavy function parameters (heavy objects, containers, etc.)
- Use `std::as_const()` for read-only range-based for loops

### Auto Keyword
- **Use `auto` for type deduction when the initializer determines the type**
- Use `auto` for iterators and complex template types when the initializer determines the type
- Use explicit types when clarity is essential (e.g., numeric literals that need specific types), and whenever the type is already known: write `T var{...}`, not `auto var{T{...}}` (see [Local Variable Initialization](#local-variable-initialization))

### Reference Qualifiers
- Use `const T&` or `T&` to "alias" a constant or variable 
- Use `const T&` to capture singleton instances
- Use `auto&&` in range-based for loops for universal references; use `std::as_const()` for read-only loops

### Pointer
- Always use `auto` as the type of local pointer whenever possible; do not use `auto*` or `const auto*`
- Use `T*` in function parameter only when it is nullable or for API-friendliness

### Attribute and Specifier Ordering
Sort constant or variable attribute and specifiers by:
1. Attributes (e.g. `[[no_unique_address]]`)
1. `static`
2. `constexpr`
3. `inline`
4. `const`
5. `volatile`
6. `T` (the unqualified type)

## Member Constant and Variable Declaration

### Declaration Order
- Declare all member variables after any member functions
- Declare all member constants after any member variables
- Declare all member constants and variables in the `protected` or `private` section at the end of the class
- Group related constants or variables together
- Order constants or variables by logical relationship, not by type
- Consider cache locality for frequently accessed members variables

### Comments
- Do not use a standalone comment line for a member variable or constant; use a trailing `///<` comment on the declaration line when a description is needed.

## Function Declaration

### Parameters
- Use `T` for 
  - Light parameters (fundamental types, trivially copyable small type, etc.), or
  - Parameters that should be copied and modified
- Use `T&` for passing parameters to be modified in-place
- Use `const T&` for read-only, heavy parameters (heavy objects, containers, etc.)
- Use `T&&` with `std::move()` for transferring ownership
- Use pointer only when really necessary

### Template
- **Use `template<typename T>` instead of `template<class T>`**
- Use normal template syntax if template parameters are explicitly used or there are specializations
- Use abbreviated function template (i.e. `auto`, `const auto&`, etc.) only when template parameters are not essential and no specializations
- Use `concept auto` to constrain abbreviated function templates' template parameters
- Reduce the use of trailing requires-clause
- Use `auto&&` or `T&&` (`T` is a template parameter) and `std::forward` to perfectly forward function parameters

### Return Type Syntax
- **Always use trailing return type** (`auto ... -> Type`) for functions
- Use `auto` or its reference without explicit type for inline function definition (e.g. simple getters that return member variables)
- Use explicit return types when function declaration and definition are separated
- Place return type on the same line whenever appropriate

### Attribute and Specifier Ordering
Sort function specifiers by:
1. Attributes (e.g. `[[noreturn]]`)
2. `static`
3. `constexpr` or `inline`
4. `virtual`

### Trailing Keywords Ordering
Sort function trailing keywords by:
1. `const`
2. `noexcept`
3. `override`
4. `final`

## The `main` Function

### Function Signature
- Always use `auto main(int argc, char* argv[]) -> int`
- Do not use other variants

```cpp
// √ Good
auto main(int argc, char* argv[]) -> int
// √ Good
auto main(int, char*[]) -> int
// × Bad
auto main() -> int
```

### Return Value
- Always write return value for `main` function
- Use `EXIT_SUCCESS` or `EXIT_FAILURE` for `main` function return value
```cpp
auto main(int argc, char* argv[]) {
    /* ... */
    return EXIT_SUCCESS;
}

auto CommandLineInterface() {
    /* ... */
    if (failed) {
        std::exit(EXIT_FAILURE);
    }
}
```

## Member Function Declaration

### Return Type Syntax
- For simple getters returning member variables, use `auto` or its reference without explicit type

```cpp
// Getters returning references/values
auto S1Length() const -> auto { return fS1Length; }
auto Name() const -> const auto& { return fName; }

// Setters
auto S1Length(double val) -> void { fS1Length = val; }

// Functions with explicit return types
auto Density() const -> double;
auto DetailTypeString() const -> std::string_view;
```

### Const Correctness
- Mark all non-modifying member functions as `const`
- Getters should always be `const`

```cpp
// const member functions
auto Calculate() const -> double;
auto Name() const -> const auto& { return fName; }
```

### Virtual Functions and Override
- **Always use `override` keyword for overridden virtual functions**
- **Mark destructors `virtual` in base classes if its derived classes might be polymorphically destructed**
- Do not overuse `final`: mark a function `final` only when preventing further overriding is a deliberate design requirement
- To avoid redundancy, a virtual function is exclusively marked by one of `virtual`, `override`, or `final`.

## Enumeration

### Use scoped enumeration
- **Never use unscoped enumeration (i.e. plain `enum`), use scoped enumeration (i.e. `enum struct`) instead**
- Use `enum struct` instead of `enum class`
- Explicitly specify the underlying type if necessary

```cpp
// √ Good
enum struct Status2 {
    Ok,
    Error,
    Pending
};

// √ Good
enum struct Status3 : unsigned char {
    Ok,
    Error,
    Pending
};

// × Bad
enum Status1 {
    Ok,
    Error,
    Pending
};
```

## Initialization

### Brace Initialization
- **Always use brace initialization `{}` for initializers**
- Only use parentheses `()` when really necessary, for example to avoid a constructor overload that takes `std::initializer_list`, or when `{}` causes `clang-format` to produce clearly wrong formatting (for example, forcing a very short initializer onto its own line).
- **Never use assignment `=` in initializer lists**
- **Omit the type when the context already supplies it:** in function arguments, assignments, return statements, and container elements, write the braced-init-list directly instead of repeating the type.

```cpp
// ✓ CORRECT: Brace initialization
template<int N>
Statistic<N>::Statistic() :
    fSumWX{Eigen::Vector<double, N>::Zero()},
    fSumWXX{Eigen::Matrix<double, N, N>::Zero()},
    fSumWX3{Eigen::Vector<double, N>::Zero()},
    fSumWX4{Eigen::Vector<double, N>::Zero()},
    fSumW{},
    fSumW2{} {
    // Same rules apply to local variable initialization
    const auto num{1.4};
    auto localSum{fSumW};
}
```

### Base Class Initialization
- Use brace initialization for base class constructors with arguments
- Order: base classes first, then member variables

### Member Initialization
- Always initialize all member variables in the constructor initializer list
- Initialize in the same order as declaration to avoid warnings
- Use brace initialization `{}` in initializer lists
- Use in-class initializers only for `constexpr` member constants

```cpp
AdaptiveMTMGenerator<M, N, A>::AdaptiveMTMGenerator(
    const InitialStateMomenta& pI, 
    const std::array<int, N>& pdgID, 
    const std::array<double, N>& mass,
    std::optional<double> thinningRatio, 
    std::optional<int> acfSampleSize) :
    Base{pI, pdgID, mass, std::move(thinningRatio), std::move(acfSampleSize)},
    fGaussian{},
    fIteration{},
    fLearningRate{},
    fRunningMean{},
    fProposalCovariance{},
    fProposalSigma{} {}
```

### Delegating Constructors
- Use brace initialization when delegating to other constructors
- Prefer delegating constructors over code duplication

```cpp
template<std::ranges::input_range S>
constexpr Statistic<1>::Statistic(const S& sample, double weight) :
    Statistic{} {  // Delegate to default constructor
    Fill(sample, weight);
}
```

### Move Semantics in Initialization
- Use `std::move()` for movable parameters in base class initialization

```cpp
Example::Example(int val, std::vector<int> vec, std::string str = {}) :
    fValue{val},                           // Value initialization
    fString{std::move(str)},               // Move initialization
    fVector{std::move(vec)},               // Move initialization
    fPointer{std::make_unique<int>(val)},  // Construction
    fOptional{42} {}                       // Optional with value
```

### Local Variable Initialization
- Use brace initialization for local variables as well
- Use `auto` with brace initialization when the initializer determines the type
- **Write the explicit type when the type is already known**: prefer `T var{...}` over `auto var{T{...}}`; never repeat the type inside the initializer
- For values initialized in place where the type is already known from context (function argument, assignment, return, or container element), use the braced-init-list directly and omit the type; the explicit-type rule above applies to declarations
- For zero-initialization, write the type explicitly: use `T var{}`, not `auto var{T{}}` or `auto var{0.}`. Empty braces carry no type for `auto`, and an explicit type makes the zero value and its type clear
- Using `auto` with a non-zero literal whose type is obvious (e.g., `auto k{2}`) remains acceptable

```cpp
double sum{};          // √ Zero-initialized double
auto sum{0.};          // × Prefer double sum{}
auto sum{double{}};    // × Redundant; prefer double sum{}

std::unique_ptr<G4DecayTable> replacement{...};        // √ Explicit type, no repeated T{...}
auto replacement{std::unique_ptr<G4DecayTable>{...}};  // × Prefer the line above
```

```cpp
auto RAMBO<M, N>::RAMBO(const std::array<int, N>& pdgID, const std::array<double, N>& mass) :
    VersatileEventGenerator<M, N, 4 * N>{pdgID, mass},
    fWeightFactor{} {
    constexpr auto po2log{0.45158270528945486};  // Brace initialization
    fWeightFactor[1] = po2log;
    for (auto k{2}; k < N; ++k) {  // Brace initialization in for-loop
        fWeightFactor[k] = fWeightFactor[k - 1] + po2log - 2 * std::log(k - 1);
    }
}
```

## Type Conversions

### General Rules
- **Always prefer C++-style casts over C-style casts** for explicit intent.
- Do not use Geant4 basic-type aliases (`G4double`, `G4bool`, `G4int`, `G4long`, `G4float`, etc.); use the corresponding built-in types (`double`, `bool`, `int`, `long`, `float`, etc.) directly, including in Geant4-derived classes and virtual overrides.

### Casting Rules
- Use `static_cast` instead of `dynamic_cast` for conversions where the target type is guaranteed at compile time
- Do not use `static_cast<std::size_t>` merely to compare with or index a container size; use `ssize` (see [Range-based For Loops and Structured Bindings](#range-based-for-loops-and-structured-bindings))
- Use `dynamic_cast` only for runtime type identification (RTTI) with check
- Avoid `const_cast` unless really necessary
- Avoid `reinterpret_cast`, consider `std::bit_cast` instead

```cpp
const auto d{3.14};
const auto i{static_cast<int>(d)};  // Better than (int)d
// √ Good: Use static_cast when the base reference is guaranteed to refer to a Derived object
auto GetDerivedAsBase() -> Derived& {
    static Derived d;
    Base& base{d}; // base is guaranteed to reference a Derived
    return static_cast<Derived&>(base); // Safe static_cast
}
// × Bad: Avoid use of dynamic_cast to reference without `try` block
const auto derived{dynamic_cast<Derived&>(base)}; // may throw `std::bad_cast` if base is not a Derived
// × Bad: Avoid use of dynamic_cast to pointer without checking for nullptr
const auto derivedPtr{dynamic_cast<Derived*>(&base)}; // derivedPtr may be nullptr if base is not a Derived
```
```cpp
class Base { public: virtual ~Base() = default; };
class Derived1 : public Base {};
class Derived2 : public Base {};

// √ Good: Use dynamic_cast for runtime type identification (RTTI) with check
auto Function(Base& base) {
    if (const auto derived1Ptr{dynamic_cast<Derived1*>(&base)}) {
        // Use derived1Ptr
    } else if (const auto derived2Ptr{dynamic_cast<Derived2*>(&base)}) {
        // Use derived2Ptr
    }
}
```

## Modern C++ Features

### Concepts and Requires Clauses
Use C++20 concepts extensively for template constraints:

```cpp
template<int N>
    requires(N > 0)
class Statistic { /* ... */ };

template<typename T>
concept Description =
    requires {
        requires std::derived_from<T, DescriptionBase<>>;
        requires Env::Singletonified<T>;
    };

// Function templates with concept constraints
auto UnpackToLeafNodeForImporting(const YAML::Node& node, 
                                  std::convertible_to<std::string> auto&&... names) 
    -> std::optional<const YAML::Node>;
```

### Auto Return Types
- **Always use `auto` with trailing return type**
- Use `[[noreturn]]` where appropriate
- Do not use `[[nodiscard]]` by default. Add it only when discarding the return value would clearly be an API misuse (for example, a value-returning `Pop`)

```cpp
[[nodiscard]] auto Pop() -> T;
auto GetPrimaryVertex() const -> const Vertex&;
auto EmitYAMLImpl(const YAML::Node& node, YAML::Emitter& emitter, bool inFlow = false) -> void;
```

### Range-based For Loops and Structured Bindings
- Use `auto&&` in range-based for loops for universal references
- Use `std::as_const()` for read-only range-based for loops
- Use placeholder names `_1`, `_2`, `_3`, etc. for unused bindings
- For container sizes and indexed loops, use `ssize` (or `std::ssize` when ADL is not available) instead of `static_cast<std::size_t>` or `.size()`; prefer `int` or `gsl::index` counters unless `std::size_t` has a clear reason
```cpp
for (int i{}; i < ssize(hitData); ++i) {
    /* ... */
}

for (auto&& [modID, splitHit] : std::as_const(fSplitHit)) {
    /* ... */
}

// use placeholder names for unused bindings
auto [weight, pdgID, p]{generator(rng)};
const auto& [p0, _1, _2, p3, p4]{momenta};
```

### Smart Pointers and Memory Management
- **Use smart pointers (`std::unique_ptr`, `std::shared_ptr`, `Mustard::Arc`) for ownership**
- Use `gsl::not_null` for non-nullable pointers
- **Prefer references over pointers when ownership is not transferred**

```cpp
std::unique_ptr<Detector> fDetector;
gsl::not_null<const Process*> fProcess;
const muc::unique_ptrvec<...>* fPrimaryVertex;  // non-owning pointer
```

## Constructor/Destructor Patterns

### Default/Delete Special Members
- **Do not provide constructor or destructor if you need a default one; compiler will implicitly define them**
- Only when necessary, explicitly `= default` or `= delete` special members

```cpp
class BadDefaultInitializedClass {
public:
    BadDefaultInitializedClass() {}
    ~BadDefaultInitializedClass() {}
    /* ... */
};

class GoodDefaultInitializedClass {
    // no explicit constructor or destructor
    /* ... */
};

class GoodProtectedDefaultInitializedClass {
protected: // use `= default` if constructor or destructor should be protected
    GoodProtectedDefaultInitializedClass() = default;
    ~GoodProtectedDefaultInitializedClass() = default;

public:
    /* ... */
};
```

### Singleton Pattern
- Use `Mustard::Env::Singleton` and its variants
- **Never write your own singleton**
```cpp
class Solenoid final : public Mustard::Detector::Description::DescriptionBase<Solenoid> {
    friend Mustard::Env::SingletonFactory;

private:
    Solenoid();
    ~Solenoid() = default;

public:
    // public interface
};
```

## Template Programming

### Template Declaration
For complex template declarations, place constraints on separate lines:

```cpp
template<typename... Ts>
    requires(sizeof...(Ts) <= 1)
class DescriptionBase;

template<int N>
    requires(N > 0)
class Statistic;
```

### Template Specialization
Declare the general template first, then specializations:

```cpp
template<int N>
    requires(N > 0)
class Statistic;

template<>
class Statistic<1> {
    // Specialization for N=1
};

template<int N>
    requires(N > 0)
class Statistic {
    // General implementation
};
```

### Explicit Template Instantiation
Declare extern templates in headers when specializations are defined in source file:

```cpp
extern template class FStream<std::ifstream>;
extern template class FStream<std::wifstream>;

extern template class File<std::ifstream>;
extern template class File<std::wifstream>;
```

## Type Aliases and Nested Classes

### Type Aliases Placement
- Put `using` declarations at the top of the public section
- Group related aliases together

```cpp
class FinderBase {
public:
    using Hit = AHit;
    using Track = ATrack;
    using Result = std::vector<Track>;

public:
    // constructors and methods...
};
```

### Nested Classes
Declare nested classes in the appropriate access section:

```cpp
class Target final : public Mustard::Detector::Description::DescriptionBase<Target> {
    /* ... */
    class MultiLayerTarget final : public ShapeBase<MultiLayerTarget> {
    public:
        enum struct ShapeDetailType {
            Flat,
            Perforated
        };

    public:
        MultiLayerTarget();
        /* ... */
    };
};
```

## Operator Overloading

### Comparison Operators
- Use C++20 three-way comparison (`<=>`) when appropriate
- Implement `operator==` for equality comparison

```cpp
template<ValueAcceptable U, muc::ceta_string N, muc::ceta_string D>
constexpr auto operator==(const Value<U, N, D>& that) const -> bool { 
    return **this == *that; 
}

template<ValueAcceptable U, muc::ceta_string N, muc::ceta_string D>
constexpr auto operator<=>(const Value<U, N, D>& that) const -> auto { 
    return **this <=> *that; 
}
```

### Conversion Operators
```cpp
constexpr operator const T&() const& { return fObject; }
constexpr operator T&() & { return fObject; }
constexpr operator T&&() && { return std::move(fObject); }
constexpr operator const T&&() const&& { return std::move(fObject); }
```

### Dereference and Arrow Operators
```cpp
constexpr auto operator*() const& -> const T& { return fObject; }
constexpr auto operator*() & -> T& { return fObject; }
constexpr auto operator*() && -> T&& { return std::move(fObject); }
constexpr auto operator*() const&& -> const T&& { return std::move(fObject); }

constexpr auto operator->() const -> const T* { return std::addressof(fObject); }
constexpr auto operator->() -> T* { return std::addressof(fObject); }
```

### Subscript Operators
```cpp
constexpr auto operator[](auto&& i) const& -> decltype(auto)
    requires requires(const T fObject) { fObject[std::forward<decltype(i)>(i)]; }
{ return fObject[std::forward<decltype(i)>(i)]; }

constexpr auto operator[](auto&& i) & -> decltype(auto)
    requires requires(T fObject) { fObject[std::forward<decltype(i)>(i)]; }
{ return fObject[std::forward<decltype(i)>(i)]; }
```

## Comments and Documentation

### Documentation
- **Use Doxygen-style comments `///` for public APIs**

```cpp
/// @brief Class for maximization based on "Whale Optimization Algorithm".
/// doi:10.1016/j.advengsoft.2016.01.008
class EMMaximization { 
    /// @brief Calculate the objective function.
    /// @param parameters The input parameters.
    /// @return The objective function value.
    auto Calculate(const std::vector<double>& parameters) -> double;
    /* ... */
};
```

```cpp
/// @brief Computes the squared Euclidean norm of a floating-point vector.
///
/// Calculates the sum of squares of all components in a numeric vector.
/// Compile-time optimized using component unpacking.
///
/// @tparam V Numeric vector type (satisfies NumericVectorFloatingPoint concept).
/// @param x Vector input (must support index-based element access).
///
/// @return Sum of squares: x₀² + x₁² + ... + xₙ².
constexpr auto NormSq(const Concept::NumericVectorFloatingPoint auto& x) {
    // implementation
}
```

- **Terminal Periods**:
  - All documentation text ends with a period (`.`), including the noun-phrase tags
    `@brief`, `@param`, `@return`, and `@tparam`.
  - Standalone `///` paragraphs and `@note`/`@warning` tags are complete sentences and
    therefore end with a period as well.
  - Multi-line `///` descriptions should have a period at the end of the final sentence.
  - A bare reference such as `doi:...` is an identifier rather than prose, so it takes no
    period.

### Implementation Comments
- Use `//` for implementation comments
- Section dividers with multiple slashes
- Placeholder comments with `/* ... */`

```cpp
///////////////////////////////////////////////////////////
// Geometry Construction
///////////////////////////////////////////////////////////

class Example {
public:
    void PublicMethod();
    /* ... */
private:
    int fMemberVar;
};
```

## Error Handling

### Exceptions
- **Use `Mustard::Throw<exception_type>()` for exceptions, do not use plain `throw` directly**
- Usually use standard library exceptions: `std::runtime_error`, `std::invalid_argument`, etc.
- Use `[[likely]]` and `[[unlikely]]` only for branches whose relative likelihood is known and strongly asymmetric
- Omit `[[unlikely]]` when the branch unconditionally ends in a `throw` expression or a call explicitly declared `[[noreturn]]`, such as `Mustard::Throw` or the fatal-severity overloads of `Geant4X::Exception` and `Geant4X::MasterException`. The runtime-severity `Geant4X::Exception`/`MasterException` overloads and `G4Exception` are not declared `[[noreturn]]`, even for fatal severities, so branches that enter them generally still need `[[unlikely]]`
- The fatal-severity overloads of `Geant4X::Exception` and `Geant4X::MasterException` (`FatalException` and `FatalErrorInArgument`) are `[[noreturn]]`: they flush output, restore the default `SIGABRT` disposition, report through `G4Exception`, and terminate by `SIGABRT`, avoiding the configured SIGABRT stack-trace handler (the `MasterException` overloads report only on the master process and terminate each calling process; every rank must call them for all processes to terminate). A fatal severity passed to a runtime-severity overload follows the same terminating path, but those overloads are not declared `[[noreturn]]` because non-fatal severities return. Do not write fallthrough returns, null checks, or other handling that assumes they can return

```cpp
if (not opened) {
    Mustard::Throw<std::runtime_error>(fmt::format("Cannot open file '{}' with mode '{}'.", outputPath, mode));
}

if (ssize(sample) > ssize(weight)) {
    Throw<std::invalid_argument>("Size of sample > size of weight.");
}
```

- Error, warning, and exception messages must be complete sentences ending with a period (`.`)
- When using `Geant4X::Exception`, `MasterException`, or `(Master)PrintWarning`, do not repeat the source or class name in the message; those helpers report the source location automatically (see [Logging and Errors](#logging-and-errors)). The same applies to `Throw`, which also reports the source location
- **Catch exceptions locally only when resolved there; otherwise do not catch:** Mustard is offline software, not an online service; an uncaught exception that terminates the run with an informative message is an acceptable and expected failure mode. The only allowed patterns are (1) catch the exception where the condition can be resolved locally (for example, recover with a meaningful fallback or convert it into an explicit handled outcome), or (2) do not catch it at all. Do not catch an exception merely to avoid an uncaught exception, to let execution continue without resolving the condition, or to pass it to a distant layer; if the catch site cannot resolve the problem, do not catch it.

### Assertions
- Use GSL `Expects(...)` for precondition and `Ensures(...)` for postcondition
- Reduce the use of `assert`
```cpp
auto Calculate(double x) {
    Expects(x > 0);
    /* ... */
    Ensures(result < 0);
    return result;
}
```

## Constexpr

### Constexpr Functions
- Use `constexpr` for compile-time evaluable functions
- Mark constructors and member functions `constexpr` when possible and reasonable

```cpp
constexpr auto NormSq(const Concept::NumericVectorFloatingPoint auto& x) {
    return [&x]<gsl::index... Is>(gslx::index_sequence<Is...>) {
        return muc::hypot_sq(x[Is]...);
    }(gslx::make_index_sequence<VectorDimension<std::decay_t<decltype(x)>>{}>());
}

constexpr auto Fill(double sample, double weight) -> void {
    const auto wx{weight * sample};
    fSumWX += wx;
    /* ... */
}
```

### Constexpr Variables
- Use `constexpr` instead of `const` or `#define` for compile-time constants
```cpp
// √ Good
constexpr auto po2log{0.45158270528945486};
// × bad
const auto alpha{1 / 137.035999084};
// × bad
#define PI 3.14159265358979324
```

## Miscellaneous Conventions

### Free Functions
- Avoid namespace-scope free functions in implementation files. Unity build combines translation units, so an otherwise file-local helper is not isolated; prefer a local lambda, a private static member function, or a named helper in an appropriate namespace.
- An anonymous namespace is not a unity-build isolation boundary: files combined into one unity translation unit share its unnamed namespace, so do not rely on anonymity to avoid collisions among production helpers/constants/objects. Anonymous namespaces remain valid for internal linkage; keep helper names unique or group related helpers in a nested named namespace.
- Test-only free functions and helper types go in a named namespace nested inside the anonymous namespace (for example `namespace { namespace TestFooSection { ... } }`), or in a test class's private static members. The named inner namespace keeps test helpers grouped and prevents collisions between anonymous namespaces merged by the unity build.
- Use a free function only when none of those fits.

### Logging and Errors
- Code that is a Geant4 extension (process, channel, physics list, geometry, ...) uses `Geant4X::Exception<G4ExceptionSeverity>` for its error paths; use `Exception<JustWarning>`/`MasterException<JustWarning>` for warnings that must go through `G4Exception`.
- Use `MasterException<TYPE>` when the report should be issued only by the master process. For a fatal severity, every rank must call it; each calling process terminates itself. Never hide a condition that every rank must handle.
- Every `Geant4X::Exception`/`MasterException` call passes a stable exception code as its first argument, or as its second argument when the severity is a runtime parameter. The recommended format is `<ApplicationOrLibrary>.<ClassOrModule>.<Description>` (for example `Mustard.HadronDecayMakeSpinPhysics.HadronNotDefined`): the application or library, the class or module that raises the error, then a short CamelCase description. Keep the code unchanged when the message wording changes, and reuse the same code for sites that report the same condition.
- Use the template-severity form (`Exception<S>`, `MasterException<S>`) when the severity is fixed, and the runtime-severity overload only when the severity varies at runtime.
- Non-Geant4 Mustard code uses ordinary `(Master)PrintInfo/Warning/Error` and `Throw`; do not force `G4Exception` into ordinary utility/test code.
- Do not repeat the source or class name in messages passed to `Geant4X::Exception`, `MasterException`, or `(Master)PrintWarning`; these helpers report the source location automatically. State the problem and the offending value instead.

```cpp
// × Redundant: the helper already reports the source location and function/class
Geant4X::Exception<FatalException>(
    "Mustard.HadronDecayInstaller.StateNotFound",
    "HadronDecayInstaller: State 'pi0' is not defined in the particle table.");
// √
Geant4X::Exception<FatalException>(
    "Mustard.HadronDecayInstaller.StateNotFound",
    "State 'pi0' is not defined in the particle table.");
```

### Lambda Expressions
- Write "one-time" functions as Lambda expressions instead of independent functions
- Use `auto` parameters for generic lambdas

```cpp
// √ Good
auto SortTrack1(std::vector<Track>& event) -> void {
    constexpr auto CompareTrackID{[](const auto& hit1, const auto& hit2) {
        return F<"TrkID">(*hit1) < F<"TrkID">(*hit2);
    }};
    std::ranges::sort(event, CompareTrackID);
}

// × Bad
namespace {

auto CompareTrackID(const auto& hit1, const auto& hit2) -> auto {
    return F<"TrkID">(*hit1) < F<"TrkID">(*hit2);
}

} // namespace

auto SortTrack1(std::vector<Track>& event) -> void {
    std::ranges::sort(event, CompareTrackID);
}
```

### Literals
- Use physical unit literals for literal values

```cpp
using namespace Mustard::LiteralUnit::Length;
using namespace Mustard::LiteralUnit::Time;
using namespace Mustard::LiteralUnit::Energy;
// or simply `using namespace Mustard::LiteralUnit`
using namespace std::string_literals;

// Usage
104_mm
3_ns
52.8_MeV
3 * MeV // bad, literal values should use literal suffix
"filename"s  // std::string literal
```

### String Formatting
- Use `fmt::format` for string formatting (not `std::format` or iostreams for formatting)
- `G4String` can be direct-initialized from `std::string_view`; when that direct construction is valid, write `G4String{view}` instead of `G4String{std::string{view}}` and avoid the redundant intermediate `std::string`

```cpp
fmt::format("Cannot open file '{}' with mode '{}'", outputPath, mode)
fmt::format("Entries of provided RDF event info ({}) is inconsistent with the dataset ({})",
            nEntry, nEntryRDF)
```

```cpp
G4String name{view};               // √ Direct construction from std::string_view
G4String name{std::string{view}};  // × Redundant intermediate std::string
```

## Macros
Minimize macro usage, prefer constexpr functions and variables.

When necessary:
- Use `ALL_CAPS` naming
- Define in implementation files when possible
- Undefine macros after use when appropriate

```cpp
#define EMLogger(level, msg, type)     \
    if (level > EMLog::ReportingLevel) \
        ;                              \
    else                               \
        EMLog().Get(level, msg, type)

// Macro with cleanup
#define MUSTARD_UTILITY_VECTOR_ARITHMETIC_OPERATOR_VECTOR2_SCALAR_OPERATORS(T) \
    /* ... macro body ... */

// Usage
MUSTARD_UTILITY_VECTOR_ARITHMETIC_OPERATOR_VECTOR2_SCALAR_OPERATORS(float)
MUSTARD_UTILITY_VECTOR_ARITHMETIC_OPERATOR_VECTOR2_SCALAR_OPERATORS(double)

#undef MUSTARD_UTILITY_VECTOR_ARITHMETIC_OPERATOR_VECTOR2_SCALAR_OPERATORS
```

## Forward Declarations
Use explicit namespace and class forward declaration when needed:

```cpp
namespace Mustard::Detector::Definition {
class DefinitionBase;
} // Mustard::Detector::Definition

class G4Material;
```

## Friend Declarations
- Declare friend at the top of class definition, before any access control labels, or
- Declare nested class as friend just after its definition

```cpp
class Solenoid final : public Mustard::Detector::Description::DescriptionBase<Solenoid> {
    friend Mustard::Env::SingletonFactory;

private:
    Solenoid();
    /* ... */
};

class Container {
    /* ... */
public:
    class iterator {
        /* ... */
    };
    friend class iterator;
};
```

## Summary Checklist

### Tooling
- [ ] Run `clang-format`

### File Organization
- [ ] Use `.h++` for headers and `.c++` for implementation files
- [ ] Include standard copyright header in all files
- [ ] Use `#pragma once` instead of traditional include guards
- [ ] Organize includes in correct order: project → framework → external → standard library
- [ ] Use full paths relative to source root for project includes
- [ ] No `#include` in `.inl` files
- [ ] Use proper namespace structure with closing comments

### Formatting
- [ ] Use 4 spaces for indentation (no tabs)
- [ ] Follow K&R brace style (brace on the same line)
- [ ] Use spaces around binary operators
- [ ] No space between function name and opening parenthesis
- [ ] Space after control statement keywords (`if`, `for`, `while`)
- [ ] Use brace initialization `{}` consistently
- [ ] Keep lambda names and initializers on the same line
- [ ] No wrapping after `=` in concept definitions
- [ ] Add empty lines between functions, classes, and namespaces
- [ ] Add empty lines after namespace opening braces
- [ ] Add empty lines before namespace closing braces
- [ ] No empty lines after functions, classes, branch opening braces
- [ ] No empty lines before functions, classes, branch closing braces

### Naming Conventions
- [ ] Use `camelCase` for local variables and constants
- [ ] Use `fPascalCase` for non-static member variables
- [ ] Use `fgPascalCase` for static member variables
- [ ] Use `PascalCase` for classes, structs, enums, type aliases, and concepts
- [ ] Use `PascalCase` for all functions
- [ ] Use `PascalCase` for namespaces (except `internal`)
- [ ] Use descriptive verb-based names for functions
- [ ] Boolean flags/queries use adjectives directly; avoid leading `Is`/`Has`/`Can` prefixes, while `Has`/`Is` in the middle is acceptable when no clearer name exists
- [ ] Template parameters use single uppercase letters or `APascalCase`
- [ ] Template parameter packs use plural forms (`Ts` or `ADescriptions`)
- [ ] Prefer non-plural names (`XyzList`, `XyzSet`); plural forms with `s`/`es` suffixes are allowed when clear and unambiguous
- [ ] Never use underscores except for structural binding placeholders
- [ ] Name Geant4 defaults `Geant4`/`G4` and write `check`/`verify` for validation; avoid `stock` and `audit` as generic labels

### Class Design
- [ ] Place single base class on same line, multiple base classes on successive lines
- [ ] Follow typical declaration order: types → constructors → destructor → functions → variables
- [ ] Define only single-line member functions in the class body; put longer ones in the `.inl`/`.c++` file
- [ ] Define member functions in the same order as they are declared, in both `.c++` and `.inl` files; keep member ordering logical
- [ ] Declare member functions before member variables
- [ ] Group related functions and variables together
- [ ] Order members by logical relationship, not type
- [ ] Declare type aliases at top of public section
- [ ] Separate the member-function group and the member-data group with a `private:`/`protected:` line, even when both are private/protected
- [ ] Use camelCase data members without `f` for public data-only aggregate structs
- [ ] Use an underlying type of at least `std::uint16_t` for bit-mask `enum struct` types
- [ ] Use American English in identifiers, comments, messages and documentation
- [ ] Mark non-modifying member functions as `const`
- [ ] Use `final` only when required by a framework (e.g., CRTP) or when preventing derivation is a deliberate design requirement; do not overuse it
- [ ] Use `virtual` destructors in base classes when needed
- [ ] Always use `override` for overridden virtual functions

### Enumeration
- [ ] Use scoped enumerations (`enum struct`) only
- [ ] Use `enum struct` instead of `enum class`
- [ ] Underlying type explicitly specified if necessary

### Initialization
- [ ] Always use brace initialization `{}`
- [ ] Initialize all member variables in constructor initializer list
- [ ] Initialize members in declaration order
- [ ] Use `std::move()` for movable parameters in initialization
- [ ] Use brace initialization for local variables
- [ ] Write the explicit type (`T var{...}`), not `auto var{T{...}}`, when the type is already known
- [ ] Use in-class initializers only for `constexpr` members
- [ ] Prefer delegating constructors over code duplication

### Functions
- [ ] Always use trailing return type syntax (`auto ... -> Type`)
- [ ] Use `const` for all non-modifying member functions
- [ ] Mark getters as `const`
- [ ] Use `auto` without explicit type for simple getters
- [ ] Use `T` for light parameters, `const T&` for heavy read-only parameters
- [ ] Use `T&` for in-place modification, `T&&` for ownership transfer
- [ ] Use `auto` for type deduction when the initializer determines the type; write the explicit type when it is already known
- [ ] Properly order function specifiers: attributes → static → constexpr → virtual
- [ ] Properly order trailing keywords: const → noexcept → override → final
- [ ] Use `main(int argc, char* argv[]) -> int` signature
- [ ] Always return explicit value from `main` function

### Type Conversions
- [ ] Prefer C++-style casts over C-style casts
- [ ] Use `static_cast` instead of `dynamic_cast` for conversions where the target type is guaranteed at compile time
- [ ] Use `dynamic_cast` only for runtime type identification (RTTI) with check
- [ ] Avoid `const_cast` unless really necessary
- [ ] Avoid `reinterpret_cast`, consider `std::bit_cast` instead
- [ ] Construct `G4String` directly from `std::string_view` where valid, without an intermediate `std::string`
- [ ] Use built-in types instead of Geant4 basic-type aliases (`G4double`, `G4bool`, `G4int`, etc.), including in Geant4-derived classes and overrides

### Modern C++ Features
- [ ] Use C++20 concepts extensively for template constraints
- [ ] Use `[[noreturn]]` where appropriate; use `[[nodiscard]]` only when discarding the return value would clearly be an API misuse (for example, a value-returning `Pop`)
- [ ] Use `[[likely]]`/`[[unlikely]]` only for branches with known, strongly asymmetric likelihood; omit `[[unlikely]]` only for a `throw` expression or an explicitly `[[noreturn]]` call
- [ ] Use `auto&&` in range-based for loops for universal references
- [ ] Use `std::as_const()` for read-only range-based for loops
- [ ] Use structured bindings with placeholder names for unused variables
- [ ] Use `ssize` (or `std::ssize` when ADL is unavailable) for container sizes and indexed loops, with `int` or `gsl::index` counters unless `std::size_t` is clearly needed
- [ ] Use smart pointers for ownership management
- [ ] Use `gsl::not_null` for non-nullable pointers
- [ ] Prefer references over pointers when ownership isn't transferred
- [ ] Use `constexpr` for compile-time evaluable functions and variables
- [ ] Use physical unit literals for literal values
- [ ] Use `fmt::format` for string formatting

### Templates
- [ ] Use `template<typename T>` instead of `template<class T>`
- [ ] Use concepts and requires clauses for template constraints
- [ ] Use abbreviated function templates when appropriate
- [ ] Use `concept auto` to constrain abbreviated templates
- [ ] Place complex constraints on separate lines
- [ ] Use `auto&&` with `std::forward` for perfect forwarding
- [ ] Declare general template before specializations
- [ ] Use explicit template instantiation declarations when needed
- [ ] Use extern templates for explicit instantiation

### Namespaces
- [ ] Use multi-level namespace definitions with `::` syntax
- [ ] Use `inline` namespaces for organization and versioning
- [ ] Always add closing namespace comments
- [ ] Never use `using namespace` in header files
- [ ] Limit `using` declarations to implementation files
- [ ] Use anonymous namespaces only for internal linkage
- [ ] Do not use anonymous namespaces as unity-build isolation boundaries for production helpers/constants
- [ ] Place test-only helper free functions and types in a named namespace nested inside the anonymous namespace (or a test class's private static members)
- [ ] Place `namespace impl` outside anonymous namespaces

### Documentation and Comments
- [ ] Use Doxygen-style `///` comments for public APIs
- [ ] Use `//` for implementation comments
- [ ] Add `@brief`, `@param`, `@return` tags for documentation
- [ ] Document parameters, return values, and exceptions
- [ ] Do not use standalone comment lines for member variables or constants
- [ ] Use section dividers with multiple slashes for organization if necessary

### Error Handling
- [ ] Use `Mustard::Throw<exception_type>()` instead of plain `throw`
- [ ] Use standard library exceptions appropriately (`runtime_error`, `invalid_argument`)
- [ ] Use GSL `Expects()` for preconditions and `Ensures()` for postconditions
- [ ] Minimize use of `assert`
- [ ] Use `Geant4X::Exception`/`MasterException<G4ExceptionSeverity>` for Geant4-extension error paths, and `(Master)PrintInfo/Warning/Error`/`Throw` outside Geant4 extensions
- [ ] Pass a stable `<ApplicationOrLibrary>.<ClassOrModule>.<Description>` exception code to `Geant4X::Exception`/`MasterException` (first argument, or second when the severity is a runtime parameter)
- [ ] Do not repeat the source or class name in `Geant4X::Exception`, `MasterException`, or `(Master)PrintWarning` messages; those helpers report the source location automatically
- [ ] Mark branches entering the runtime-severity `Geant4X::Exception`/`MasterException` overloads or `G4Exception` as `[[unlikely]]` when applicable; they are not `[[noreturn]]`, even for fatal severities
- [ ] Do not write fallthrough returns, null checks, or other guards after the fatal-severity overloads of `Geant4X::Exception` or `Geant4X::MasterException`; they are `[[noreturn]]` and terminate by `SIGABRT`
- [ ] Catch exceptions only where they are resolved locally; otherwise do not catch them (uncaught exceptions are acceptable)

### Best Practices
- [ ] Follow principle of least surprise
- [ ] Maintain consistency with existing code
- [ ] Prioritize readability and maintainability
- [ ] Use `const` correctness extensively
- [ ] Use `const` for all unmodified local variables
- [ ] Use `const T&` for read-only heavy parameters
- [ ] Write "one-time" functions as lambdas instead of independent functions
- [ ] Avoid namespace-scope free functions in implementation files; prefer local lambdas, private static members, or named namespace helpers (unity build)
- [ ] Avoid namespace-scope variables/constants, including anonymous/internal-linkage ones; prefer local/private static forms (unity build)
- [ ] Minimize macro usage, prefer constexpr alternatives
- [ ] Use proper forward declarations
- [ ] Place friend declarations at top of class definition
- [ ] Use Mustard singleton patterns instead of writing custom ones
- [ ] Use `Mustard::Env::Singleton` instead of writing custom singletons
- [ ] Don't provide constructors/destructors if default ones are sufficient

### Code Review Focus Areas
- [ ] Readability and maintainability
- [ ] Performance considerations
- [ ] Consistency with existing codebase
- [ ] Naming convention compliance
- [ ] Const correctness
- [ ] Proper initialization
- [ ] Memory management and ownership
- [ ] Modern C++ feature usage
- [ ] Error handling approach
- [ ] Exception safety (if applicable)
- [ ] Template constraints and concepts
- [ ] Testability and documentation

## Maintainer
[**@zhao-shihan**](https://github.com/zhao-shihan)

Thank you for contributing to Mustard!
