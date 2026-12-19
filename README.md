# COE 502 project: PageRank with OpenMP

Frnas Bukhari

- `src/` serial and OpenMP PageRank (`graph.h` read the graph for both)
- `analysis.ipynb` run the experiment and create plots
- `results/` timings and correctness check and plots
- `report.tex` / `report.pdf` the report

## Build

Needs gcc with OpenMP. On Windows I used WinLibs (`winget install BrechtSanders.WinLibs.POSIX.UCRT`), then:

```
build.bat
```

which run the `gcc -O2 -fopenmp -Wall -static` for both programs and puts them in `bin\`.


## Run

```
bin\pagerank_serial.exe dataset\pr_u100k_1m.txt
bin\pagerank_omp.exe dataset\pr_u100k_1m.txt -n 8 -s dynamic -c 64
```

Options: `-n` threads, `-s static|dynamic`, `-c` chunk size, `-i` max iterations (default 100),
`-t` tolerance (default 1e-10, `-t 0` runs exactly `-i` iterations), `-o file` to save the ranks.
The time printed at the end does not include reading the graph.

## Experiments

```
pip install jupyterlab matplotlib
jupyter lab analysis.ipynb
```

I ran experiment with the laptop plugged in, other apps closed and the High performance
power plan on, since otherwise the times jumped around by up to 2x.

To rebuild the report: `pdflatex report.tex`.
