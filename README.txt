Chromo M17.9 R5.2 Dependency Evidence Collector

Install in the existing ~/Chromo workspace:
  cd ~/Chromo
  tar -xzf ~/storage/downloads/Chromo-M17.9-R5.2-Dependency-Evidence.tar.gz -C .
  python3 scripts/m17.9-r5.2-dependency-evidence.py

Output:
  build-m17.9-r5/M17.9-R5.2-DEPENDENCY-EVIDENCE.md

Read-only source inspection. It does not modify upstream Ace, create fake GN files,
or claim that an Android GN graph has been generated.
