# Changelog

Notable changes to this repo. The format follows [Keep a Changelog][format],
and versions follow [Semantic Versioning][semver]; how to release:
[docs/kit/build.md][versioning].

## [Unreleased]

## [0.11.1] - 2026-12-13

- Move Markdown link definitions to the end of each document and sync the shared kit from
  `cmake_template` v0.14.3.

## [0.11.0] - 2026-12-09

- Replace `nom::base_enum`, `nom::base_force_inline` and `nom::base_compiler_workarounds` with
  one header-only CMake target, `nom::base_headers`. Link it directly for the macro headers
  or use them through `nom::util`. The include paths stay the same.

## [0.10.0] - 2026-12-09

- Add scoped GCC 16 diagnostic macros and a function-level noinline workaround in `<base/util/compiler_workarounds.h>`.

## [0.9.0] - 2026-12-02

- Export the microsecond system clock as `nom::clock` from `nom.util`, including UTC text and Unix timestamp conversions.

## [0.8.0] - 2026-12-02

- Rename `nom::config_path` to `nom::cfg_path` and define the type and constructor in one module partition.

## [0.7.1] - 2026-12-02

- Document how to synchronize direct and transitive dependents with each `base` release.

## [0.7.0] - 2026-12-02

- Import `nom.util` and link `nom::util` in place of `nom.url` and `nom::base_url`.
  The module provides URLs, home-prefix expansion, and plain and gzip file streams.
- Add `nom::config_path` to `nom.config_types`. Construction expands a leading home
  directory and preserves the spelling of the remaining path.

## [0.6.1] - 2026-11-24

- Support CMake 4.5 native `import std` and retain CMake 4.4 support through cmake_template v0.14.1.

## [0.6.0] - 2026-11-12

### Changed

- Publish the current library from a new root commit and retire earlier release tags.
  Consumers must update their pinned base commit; public APIs and runtime behavior are unchanged.
- Consolidate the current configuration types, enum and forced-inlining macros, and URL module
  in this release, with the existing source and installed-package integration checks.

[format]: https://keepachangelog.com/en/1.1.0/
[semver]: https://semver.org
[versioning]: docs/kit/build.md#versioning
