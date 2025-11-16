#!/usr/bin/env python3

import subprocess
import matplotlib.pyplot as plt

import time

x = 2048
y = 1024
z = 2024
t = 1
exec = "../cmake-build-release/CORDS_Engine"
records = []
PRINT_FULL_DEBUG = True
PRINT_STATUS = True
def mean(l):
    return sum(l) / float(len(l))
def median(l):
    return sorted(l)[len(l) // 2]

def print_debug(info):
    (w,s,g,t) = info
    print(f"Setup time: {s:.3f}s")
    print(f"Generation time: {g:.3f}s")
    print(f"Mean tick time: {mean(t):.3f}s")
    print(f"Max single tick time: {max(t):.3f}s")
    print(f"Min single tick time: {min(t):.3f}s")

def show_gen_times(records):
    x = [e[0] for e in records]
    gt = [e[2] for e in records]
    gt0 = [gt[0]/float(w) for w in x]
    plt.plot(x, gt, label='Measured Generation Time')
    plt.plot(x, gt0, label='Theoretically Optimal Generation Time')
    plt.xlabel('Worker Count')
    plt.ylabel('Generation Time')
    plt.title('Measured Generation Time vs Theoretically Optimal Generation Time')
    plt.show()

for w in range(1,24):
    if PRINT_STATUS:
        print(f"Executing test {w=} {x=} {y=} {z=} {t=}")
    start = time.perf_counter()
    p = subprocess.Popen(
        [exec, str(w), str(x), str(y), str(z), str(t)],
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True
    )
    out, err = p.communicate()
    l = out.splitlines()
    setup = float(l[0])
    chunk_gen = float(l[1])
    ticks = []
    for e in l[2:]:
        t0 = float(e)
        ticks.append(t0)
    elapsed = time.perf_counter() - start
    if PRINT_STATUS:
        print(f"Finished test in {elapsed:.3f} seconds")
    data = (w, setup, chunk_gen, ticks)
    if PRINT_FULL_DEBUG:
        print_debug(data)
    records.append(data)
print(records)
### gen time
show_gen_times(records)