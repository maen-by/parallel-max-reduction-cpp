# Parallel Reduction in C++ (Threads + OpenMP)

## Overview
This project implements a **parallel reduction framework** that reduces a large array
into a **single value**.

The MAX operation is used as a demonstration, but the same structure can be applied to
other reductions such as MIN, SUM, logical OR, etc.

## Implementations
1. Serial scan (baseline)
2. Manual multithreading using `std::thread` with recursive divide-and-conquer reduction
3. OpenMP reduction for performance comparison

## Techniques Used
- C++
- std::thread
- OpenMP
- Divide & Conquer
- Performance benchmarking using `std::chrono`

## Build
Built and tested using **Visual Studio** with OpenMP support enabled.

## Results
Benchmark outputs and measurements are available in the `results/` directory.

