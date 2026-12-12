# Common definitions

`base` owns reusable definitions shared by Nomisma's core libraries.

- [Configuration types][config-types]: storage types, eligibility traits, construction and
  CMake integration.
- [Configuration types and serialization dependencies][types-design]: the boundary
  between common data and format-specific adapters.
- [Utilities][utilities] covers the UTC system clock, file streams, home-directory expansion, enum macros, forced inlining, compiler workarounds and URLs.

The package exports `nom::config_types`, `nom::util` and the header-only `nom::base_headers`.
The public modules are `nom.config_types` and `nom.util`, under `src/base/config_types/` and
`src/base/util/` respectively.

[config-types]: config_types.md
[types-design]: config_types_design.md
[utilities]: utilities.md
