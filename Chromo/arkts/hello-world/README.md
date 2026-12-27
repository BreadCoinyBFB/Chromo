# hello-world (ArkTS-subset fixture)
Compile and run (Termux, after building es2abc and ark_js_vm):

    cp arkts/hello-world/entry.ets /tmp/entry.ts      # es2abc selects the parser by extension / --extension
    build/es2abc --extension ts --output out.abc /tmp/entry.ts
    build/chromo run-bytecode out.abc

Expected output: `hello from the ArkTS fixture` and `fib(20)=6765`.
Status: see docs/compatibility-and-results.md (tests/test-ark.sh reports what es2abc actually does with this file).
