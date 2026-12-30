# Exhaustive testing, recalculated

Complete testing is still impossible. But "we can't test all of that" is a claim worth recalculating every few years.

These two small C programs revisit classic examples from software testing and time them on your machine.

| Program | Classic example | Then | On a 2-CPU cloud virtual machine, Dec 2026 |
|---|---|---|---|
| `sqrt32` | Doug Hoffman's 32-bit square root test: 4,294,967,296 inputs | About 6 minutes on a MasPar; Hoffman reports 65,536 processors | 24 seconds (measured) |
| `myers` | Glen Myers' loop: about 119 trillion paths | About a billion years at one test every five minutes | About 1.7 days (projected) |

The last column comes from [this run](results/2026-12-29-cloud-vm.txt). Times vary from machine to machine, so [compare the other runs](results/README.md) too.

## Run it

You need a C compiler and `make`. On a Mac, `xcode-select --install` provides both. On Windows, use WSL.

```
make run
```

It takes about a minute on a small machine. Every CPU is used by default; set `THREADS=1` to use one.

No compiler? Open the repository in a GitHub Codespace and run the same command, or fork it and start "Run the tests" from the Actions tab.

## What each program does

**`sqrt32`** runs every 32-bit input through an integer square root and checks each answer two ways: against the C library, and against the definition of a square root. It then projects the time for every 64-bit input.

**`myers`** follows the paths through a toy program with the same shape as Myers' loop: five ways through the body, up to 20 times round. It checks every path up to 14 times round (7.6 billion), then projects the time for all 20. Pass a number to change the depth, such as `./myers 15`. Each step up takes about five times longer.

## What this doesn't show

- **It isn't the code Hoffman tested.** He was QA manager at the company that made the parallel supercomputer, and the square root he tested was part of its microcode. The input space is the same, but the comparison is illustrative.
- **The processor count is Hoffman's.** His article says 65,536, but a survey of supercomputers from the period lists MasPar's [MP-1](https://www.netlib.org/utk/papers/advanced-computers/mp-1.html) and [MP-2](https://www.netlib.org/utk/papers/advanced-computers/mp-2.html) with 16,384 at most.
- **The 64-bit and 20-times-round figures are projections.** Neither was run in full.
- **`myers` doesn't start each path over.** It builds each path on a shorter one it has already followed, so every path costs only one more trip round the loop. Run separately, the paths would average 19.75 trips each, and 1.7 days would become roughly a month.
- **Every path isn't every test.** `myers` follows each path from one starting value. Other values could behave differently.
- **These are easy cases.** The inputs are small, each test takes nanoseconds and there is an independent way to check every answer. Most software has none of those advantages.

## Sources

- Douglas Hoffman, ["Exhausting Your Test Options"](https://github.com/associationforsoftwaretesting/ast-bbst-materials/blob/master/Foundations/Readings/Hoffman_Exhaust_Options.pdf), STQE, July/August 2003
- Cem Kaner, ["The Impossibility of Complete Testing"](https://github.com/associationforsoftwaretesting/ast-bbst-materials/blob/master/Foundations/Readings/Kaner_impossibility.pdf), 1997
- Cem Kaner and James Bach, [BBST Foundations slides](https://github.com/associationforsoftwaretesting/ast-bbst-materials/blob/master/Foundations/slidesBBSTFoundationsNov2010.pdf), 2010
- Glenford Myers, *The Art of Software Testing*, 1979

## License

[MIT](LICENSE)
