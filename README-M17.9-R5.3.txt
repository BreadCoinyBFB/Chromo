M17.9 R5.3 — Build Provider Audit

Install from the existing ~/Chromo workspace:
  cd ~/Chromo
  tar -xzf ~/storage/downloads/Chromo-M17.9-R5.3-Build-Provider-Audit.tar.gz -C .
  python3 scripts/m17.9-r5.3-build-provider-audit.py

Output:
  build-m17.9-r5/M17.9-R5.3-BUILD-PROVIDER-AUDIT.md

This is a read-only audit. It searches the current workspace for real GN
providers for the missing imports and unresolved labels. It does not create
compatibility stubs, GN args, fake targets, or libraries, and it does not
claim that a text occurrence proves a valid GN dependency provider.
