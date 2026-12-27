// M1 fixture: ArkTS written inside the TypeScript-compatible subset so OpenHarmony's es2abc can compile it directly
// (a real HAP build first runs ArkTS through the Node-based ets-loader to produce JS/TS; that step is not part of M1).
// Uses only print(), which the standalone ark_js_vm provides. No ArkUI.
function fib(n: number): number {
  return n < 2 ? n : fib(n - 1) + fib(n - 2);
}
const greeting: string = "hello from the ArkTS fixture";
print(greeting);
print("fib(20)=" + fib(20));
