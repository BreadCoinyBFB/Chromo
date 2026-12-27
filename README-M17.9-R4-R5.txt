Chromo M17.9 R4/R5 overlay
Extract into ~/Chromo (do not create a versioned project directory).
Run:
  python3 scripts/m17.9-r4-ace-source-audit.py --root "$HOME/Chromo"
  bash scripts/m17.9-r5-gn-build-gate.sh
R4 audits actual source. R5 fails closed until a real Android GN port root,
explicit args and approved targets exist. No Ace build is claimed by this package.
