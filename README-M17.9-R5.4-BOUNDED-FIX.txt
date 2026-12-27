M17.9 R5.4 BOUNDED SCAN FIX

This replaces the slow workspace-wide scanner. It checks only the source roots relevant to the four unresolved GN labels. It is read-only against upstream Ace and build configuration. A missing provider in these roots is NOT proof of absence from the entire workspace.

Install:
cd ~/Chromo
tar -xzf ~/storage/downloads/Chromo-M17.9-R5.4-Bounded-Fix.tar.gz -C .
python3 scripts/m17.9-r5.4-port-implementation-map.py

Expected runtime should be much shorter than scanning all of ~/Chromo. Output remains under build-m17.9-r5/.
