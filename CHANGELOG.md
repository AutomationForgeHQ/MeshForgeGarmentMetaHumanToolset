# MeshForgeGarmentMetaHumanToolset

Every released version of MeshForgeGarmentMetaHumanToolset, newest first. A release publishes **one** section of this
file — the one whose heading matches its tag — as its release notes; for an `open` plugin those
notes are posted to Discord `#releases` automatically. Write for someone who installs the plugin,
not for the commit log.

Headings are `## <x.y.z> — <date>`. Use `Added` / `Changed` / `Fixed` / `Compatibility` /
`Known issues`, only the ones that apply.

## 0.1.1 — 2026-12-01

### Fixed
- The toolset now reports its version from the plugin descriptor, so an agent is always told the
  version that is installed. It was written into the code and would have gone stale on the next update.

### Compatibility
- Rebuilt for MeshForge 0.3.4, whose public headers changed. Needs MeshForge 0.3.4; update the two
  together.

## 0.1.0 — 2026-12-01

### Added
- Agent tools for MeshForge Garment for MetaHuman: make one wrapped garment into a parametric outfit, fit it to characters, and put it on them.

### Compatibility
- Needs MeshForgeGarmentMetaHuman 0.1.0.
