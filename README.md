# Employee Performance & KPI Dashboard (CLI in C)

A command-line application built in C to manage employee profiles, track task performance logs, and compute appraisal KPIs using dynamic memory allocation.

## Features
- **Dynamic Memory Management:** Uses `malloc`, `realloc`, and `free` for variable-sized employee arrays and task logs.
- **KPI Computation:** Calculates Productivity Score, Reliability Index, and Weighted Overall Score.
- **Ranking & Flagging:** Sorts employees by overall KPI score and flags underperformers or high error rates.
- **Filtering & Statistical Reports:** Filter by department or month and generate Mean & Median summary reports.
- **Demo Mode:** Includes a built-in sample data loader for quick testing and demonstrations.

## How to Compile and Run
```bash
gcc -Wall -Wextra kpi_dashboard.c -o kpi_dashboard
./kpi_dashboard
