M17.9 R5.4 optimized single-pass implementation map
Install over the existing R5.4 script:
  cd ~/Chromo
  tar -xzf ~/storage/downloads/Chromo-M17.9-R5.4-Single-Pass-Fix.tar.gz -C .
  python3 scripts/m17.9-r5.4-port-implementation-map.py
This performs one os.walk of ~/Chromo and reads each BUILD.gn once. It does not modify Ace source or GN build files. It only writes R5.4 reports.
