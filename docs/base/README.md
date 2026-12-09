# Common definitions

`base` owns reusable definitions shared by Nomisma's core libraries.

- [Configuration types](config_types.md): storage types, eligibility traits, construction and
  CMake integration.
- [Configuration types and serialization dependencies](config_types_design.md): the boundary
  between common data and format-specific adapters.
- [Utilities](utilities.md) covers the UTC system clock, file streams, home-directory expansion, enum macros, forced inlining, compiler workarounds and URLs.

The package exports `nom::config_types`, `nom::util`, and the macro-only targets
`nom::base_enum`, `nom::base_force_inline` and `nom::base_compiler_workarounds`. The public modules are `nom.config_types`
and `nom.util`, under `src/base/config_types/` and `src/base/util/` respectively.
