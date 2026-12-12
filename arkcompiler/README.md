# arkcompiler/
Holds **only** a dependency reference (no vendored OpenHarmony tree).
- `PINNED_REVISION` is written by `scripts/pin-sources.sh <ref>` (not yet run: authoring sandbox had no network).
- Sources are cloned to `third_party/` (git-ignored). Local patches for Android/Bionic go in `arkcompiler/patches/` once they exist.
