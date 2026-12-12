// Minimal ArkTS program for M1 bytecode verification.
// Uses only print(), which the standalone ets_runtime VM provides.
function fib(n: number): number {
  return n < 2 ? n : fib(n - 1) + fib(n - 2);
}
print("hello from ark bytecode");
print("fib(20)=" + fib(20));
