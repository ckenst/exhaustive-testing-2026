# Timings by machine

Every run below tested all 4,294,967,296 inputs and all 7,629,394,530 paths up to 14 times round the loop, with no failures.

| Machine | Threads | `sqrt32` | `myers`, 14 times round | `myers`, all 20 (projected, reusing shared prefixes) | Output |
|---|---|---|---|---|---|
| Cloud virtual machine, Linux | 2 | 24.4 seconds | 9.6 seconds | 41.7 hours | [Dec 29](2026-12-29-cloud-vm.txt) |
| GitHub Actions, Linux | 4 | 29.4 seconds | 10.2 seconds | 44.4 hours | [Dec 29](2026-12-29-github-actions.txt) |
| GitHub Actions, Linux | 4 | 14.4 seconds | 5.6 seconds | 24.3 hours | [Dec 30](2026-12-30-github-actions.txt) |
| GitHub Actions, macOS | 3 | 28.6 seconds | 6.5 seconds | 28.3 hours | [Dec 29](2026-12-29-github-actions.txt) |
| GitHub Actions, macOS | 3 | 31.6 seconds | 5.9 seconds | 25.6 hours | [Dec 30](2026-12-30-github-actions.txt) |
| Apple Silicon Mac | 2 | 18.1 seconds | 3.3 seconds | 14.3 hours | [Dec 30, run 1](2026-12-30-apple-silicon-mac.txt) |
| Apple Silicon Mac | 2 | 18.2 seconds | 3.2 seconds | 13.9 hours | [Dec 30, run 2](2026-12-30-apple-silicon-mac.txt) |
| Apple Silicon Mac | 12 | 5.2 seconds | 1.1 seconds | 4.6 hours | [Dec 30](2026-12-30-apple-silicon-mac-12-threads.txt) |
| Windows 11 PC, AMD Ryzen 7 7730U | 16 | 8.9 seconds | 3.2 seconds | 13.7 hours | [Dec 30](2026-12-30-windows-pc.txt) |

Dates are in UTC.

## Reading the table

- **The same setup can give different times.** The two Linux runs on GitHub Actions used the same code and 4 threads, but one took about twice as long. The logs don't record the processor, so they can't show why.
- **The Windows PC was built differently.** It used Microsoft's compiler and a stand-in for the threading library, so it isn't a like-for-like comparison, and `make run` won't reproduce it.
- **Threads aren't cores.** Two threads can share one processor core, so twice the threads doesn't mean twice the speed.
