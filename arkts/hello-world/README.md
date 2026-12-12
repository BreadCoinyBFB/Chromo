ArkTS here is a syntactic subset used only to name the fixture. The classic toolchain compiles ArkTS (dynamic) via ets-loader/TypeScript transformation to JS, then es2abc -> .abc.
  Exact flags are UNVERIFIED; check `es2abc --help` of the pinned revision (e.g. `es2abc --module --output hello.abc hello.js`).
Run: chromo run-bytecode hello.abc   (expected: two lines of output, exit 0)
Status: NOT yet compiled/executed by the author (no network in authoring sandbox).
