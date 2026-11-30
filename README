# xv6-riscv: Priority-Aware Process Migration & Load Balancing

Repo: https://github.com/Kavin-Ilananal/xv6-scheduler-migration

## Overview

Modifies the xv6 RISC-V multiprocessor scheduler to add **CPU affinity** (each process gets a preferred CPU) and **priority-aware load balancing** (migrating lower-priority processes to idle cores).

Stock xv6 lets any runnable process run on whichever core grabs it first, so processes bounce between cores with no regard for load or priority. This project pins processes to a CPU at creation, then moves only lower-priority work to underutilized cores, aiming to cut migration overhead and total execution time on compute-heavy workloads.

The scheduling approach is inspired by the dynamic rescheduling ideas in Llumnix (OSDI '24; see [References](#references)): migrate work across workers at runtime to balance load, with priority-aware treatment, applied here to OS processes and CPU cores instead of LLM requests across serving instances.

## Design

- **Affinity:** `allocproc()` assigns each new process a `preferred_cpu` round-robin across the CPUs.
- **Strict scheduling:** `scheduler()` on each CPU only runs `RUNNABLE` processes whose `preferred_cpu == cpuid()`, one process per scan.
- **Priority:** per-process `priority` (0–10) set via the `setpriority()` syscall.
- **Load balancing:** `balance()` is invoked periodically (timer-driven) and from `kexit()` so a freed CPU immediately picks up queued lower-priority work from a loaded core. Only lower-priority processes are migrated.
- **Time slice:** timer interval raised from 1,000,000 to 2,500,000 cycles (~0.25 s), reducing context-switch frequency.

## Changes vs. upstream xv6-riscv

### Build system (`Makefile`)
| Change | Why |
|---|---|
| `CPUS := 3` → `CPUS := 4` | Default QEMU config now matches `NCPU` |
| Added `riscv64-none-elf-` to toolchain autodetect | Support for `riscv64-none-elf` GCC installs |
| `CFLAGS += -march=rv64gc`; `.S` rule also passes `-march=rv64gc` | Explicit ISA; avoids toolchain default-ISA assembler/linker issues |
| Added `$U/_bench` and `$U/_schedtest` to `UPROGS` | Builds benchmark programs into `fs.img` |

### Kernel
| File | Change |
|---|---|
| `kernel/param.h` | `NCPU` 8 → 4 (removes phantom CPUs 4..7) |
| `kernel/proc.h` | `struct proc` gains `int priority; int preferred_cpu;` |
| `kernel/proc.c` | `static int next_cpu` counter; `allocproc()` assigns `preferred_cpu`; `scheduler()` rewritten for strict affinity (one process per loop, `wfi` when idle); `kexit()` calls `balance()` |
| `kernel/start.c`, `kernel/trap.c` | Timer interval 1,000,000 → 2,500,000 (first timer and every re-arm) |
| `kernel/syscall.h` | `SYS_setpriority` (25), `SYS_getticks` (27), `SYS_getcpuid` (29) |
| `kernel/syscall.c` | Registered `sys_setpriority`, `sys_getticks` in the dispatch table |
| `kernel/sysproc.c` | `sys_setpriority` (rejects values outside 0–10), `sys_getticks` (returns `ticks`), `sys_getcpuid` (returns `cpuid()`) |

### User space
| File | Change |
|---|---|
| `user/user.h`, `user/usys.pl` | Stubs for `setpriority(int)`, `getticks()`, `getcpuid()` |
| `user/bench.c` | **New.** CPU-bound workload: `bench <priority> <duration>`; duration 1 → 2B, 2 → 2.5B, otherwise 4B loop iterations; prints START / RUNNING / FINISH |
| `user/schedtest.c` | **New.** Stress test: 10 rounds × 12 `bench` processes with mixed priorities (0–9) and durations (1–3); reports ticks per round, total, and per-process average |

## Build & Run

**Prerequisites:** RISC-V GNU toolchain (`riscv64-unknown-elf-`, `riscv64-elf-`, `riscv64-none-elf-`, `riscv64-linux-gnu-` or `riscv64-unknown-linux-gnu-`) and QEMU with `riscv64-softmmu`, both on `PATH`.

```sh
git clone https://github.com/Kavin-Ilananal/xv6-scheduler-migration
cd xv6-scheduler-migration
make clean
make qemu            # 4 CPUs by default; override with: make qemu CPUS=2
```

Inside the xv6 shell:

```sh
schedtest            # 10 rounds x 12 mixed-priority processes
bench 5 1            # single run: priority 5, 2B iterations
```

Exit QEMU with `Ctrl+A` then `X`.

## Benchmarks

Metrics: total execution ticks (`uptime()`), completion latency of high-priority processes, and host CPU utilization, across short / medium / long workloads, compared to baseline xv6.

| Workload | Without migration | With migration |
|---|---|---|
| Long (mixed long/medium/short, up to 4B iterations) | 156 ticks | 114 ticks (~27% faster) |
| Medium (2B–3B iterations) | ~115 ticks | ~115 ticks (`balance()` on `kexit` amortizes overhead) |

Trade-offs: batch completion time drops with migration; individual high-priority completion time rises slightly; host CPU utilization ~35% with migration vs ~25% without under heavy load.

Full step-by-step experiment log: `Project Report.docx`.

## Known Limitations

- `sys_getcpuid` is defined, but not yet registered in the `syscalls[]` table or declared `extern` in `kernel/syscall.c`, so `getcpuid()` currently does not work.
- `p->priority` is not initialized in `allocproc()`.
- `allocproc()` uses a hardcoded `% 4`; it should use `NCPU`.
- `bench.c` loop counter `i` is an `int`, so iteration counts above 2^31−1 (duration 2 and 3) overflow.

## References

This project's design (runtime migration for load balancing, with priority-aware scheduling) was implemented with reference to:

> Biao Sun, Ziming Huang, Hanyu Zhao, Wencong Xiao, Xinyi Zhang, Yong Li, Wei Lin.
> **Llumnix: Dynamic Scheduling for Large Language Model Serving.**
> *18th USENIX Symposium on Operating Systems Design and Implementation (OSDI '24)*, July 2024. Alibaba Group.
> [arXiv:2406.03243](https://arxiv.org/abs/2406.03243) | [USENIX PDF](https://www.usenix.org/system/files/osdi24-sun-biao.pdf) | [ACM DL](https://dl.acm.org/doi/10.5555/3691938.3691948)

```bibtex
@inproceedings{sun2024llumnix,
  title     = {Llumnix: Dynamic Scheduling for Large Language Model Serving},
  author    = {Sun, Biao and Huang, Ziming and Zhao, Hanyu and Xiao, Wencong and Zhang, Xinyi and Li, Yong and Lin, Wei},
  booktitle = {18th USENIX Symposium on Operating Systems Design and Implementation (OSDI 24)},
  year      = {2024}
}
```

xv6 is from MIT PDOS: https://github.com/mit-pdos/xv6-riscv

## Original xv6 Documentation

xv6 is a re-implementation of Dennis Ritchie's and Ken Thompson's Unix
Version 6 (v6).  xv6 loosely follows the structure and style of v6,
but is implemented for a modern RISC-V multiprocessor using ANSI C.

### Acknowledgments

xv6 is inspired by John Lions's Commentary on UNIX 6th Edition (Peer
to Peer Communications; ISBN: 1-57398-013-7; 1st edition (June 14,
2000)).  See also https://pdos.csail.mit.edu/6.1810/, which provides
pointers to on-line resources for v6.

The following people have made contributions: Russ Cox (context switching,
locking), Cliff Frey (MP), Xiao Yu (MP), Nickolai Zeldovich, and Austin
Clements.

We are also grateful for the bug reports and patches contributed by
Abhinavpatel00, Takahiro Aoyagi, Marcelo Arroyo, Hirbod Behnam, Silas
Boyd-Wickizer, Anton Burtsev, carlclone, Ian Chen, clivezeng, Dan
Cross, Cody Cutler, Mike CAT, Tej Chajed, Asami Doi,Wenyang Duan,
echtwerner, eyalz800, Nelson Elhage, Saar Ettinger, Alice Ferrazzi,
Nathaniel Filardo, flespark, Peter Froehlich, Yakir Goaron, Shivam
Handa, Matt Harvey, Bryan Henry, jaichenhengjie, Jim Huang, Matúš
Jókay, John Jolly, Alexander Kapshuk, Anders Kaseorg, kehao95,
Wolfgang Keller, Jungwoo Kim, Jonathan Kimmitt, Eddie Kohler, Vadim
Kolontsov, Austin Liew, l0stman, Pavan Maddamsetti, Imbar Marinescu,
Yandong Mao, Matan Shabtay, Hitoshi Mitake, Carmi Merimovich,
mes900903, Mark Morrissey, mtasm, Joel Nider, Hayato Ohhashi,
OptimisticSide, papparapa, phosphagos, Harry Porter, Greg Price, Zheng
qhuo, Quancheng, RayAndrew, Jude Rich, segfault, Ayan Shafqat, Eldar
Sehayek, Yongming Shen, Fumiya Shigemitsu, snoire, Taojie, Cam Tenny,
tyfkda, Warren Toomey, Stephen Tu, Alissa Tung, Rafael Ubal, unicornx,
Amane Uehara, Pablo Ventura, Luc Videau, Xi Wang, WaheedHafez, Keiichi
Watanabe, Lucas Wolf, Nicolas Wolovick, wxdao, Grant Wu, x653, Andy
Zhang, Jindong Zhang, Icenowy Zheng, ZhUyU1997, and Zou Chang Wei.

### Error Reports

Please send errors and suggestions to Frans Kaashoek and Robert Morris
(kaashoek,rtm@mit.edu).  The main purpose of xv6 is as a teaching
operating system for MIT's 6.1810, so we are more interested in
simplifications and clarifications than new features.
