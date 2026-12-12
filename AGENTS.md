# AGENTS.md

<!-- repo-description:begin -->
`base` owns common definitions for Nomisma's core libraries: format-independent
configuration types, path and file-stream utilities, enum and forced-inlining macros, and an owning
HTTPS/WSS URL module. URL parsing uses Boost.URL and gzip streams use Boost.Iostreams.
Catch2 is used only for tests. Start with
[docs/base/README.md][base].
<!-- repo-description:end -->

Read and follow the rules every Nomisma repo shares: @docs/kit/agents.md

Rules for this repo alone follow below.

- When releasing a change to `base`, update every direct dependent's submodule pin, even if
  it needs no source edits. Release in dependency order and advance transitive consumers to
  those releases. Verify that every recursive `external/base` pin resolves to the commit
  tagged by the new `base` version.
- Sources live in `src/base/config_types/` and `src/base/util/`. Preserve module `nom.config_types` and target
  `nom::config_types`; these names intentionally differ from the repository name. There is
  currently no `nom.base` umbrella module. The installed CMake package is `base`.
- `<base/util/enum.h>` provides only `NOM_ENUM(name, underlying_type, ...)` and `NOM_ENUM_TO_STRING`
  through the header-only target `nom::base_headers`. `NOM_ENUM` declares a scoped enum with an
  explicit underlying type. Keep internal helpers under `NOM_ENUM_DETAIL_`.
- `<base/util/force_inline.h>` provides `NOM_FORCE_INLINE` through `nom::base_headers`.
  It includes `inline` and requires `gnu::always_inline` support; keep annotated definitions
  reachable by importing callers. Use selectively and verify critical call sites in generated code.
- Export `<base/util/compiler_workarounds.h>` through the same `nom::base_headers` target.
  Keep `nom::base_headers` a public dependency of `nom::util`.
- `nom.util` exports `nom::url` through `nom::util`. Keep Boost types out of its public
  signatures, preserve encoded request targets, and keep `nom::config_types` and `nom::base_headers`
  independent of Boost at the link/interface level.
- Keep format-specific parsers, mappings, conversion checks and dependencies in their adapter
  repositories. Common config wrappers are transparent storage; applications validate domain
  rules and adapters validate source representations.

[base]: docs/base/README.md
