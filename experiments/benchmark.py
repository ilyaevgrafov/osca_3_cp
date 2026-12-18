import csv
import os
import subprocess
from pathlib import Path

os.chdir(Path(__file__).resolve().parent.parent)

cpu_sets = {
    1: "0",
    2: "0,2",
    4: "0,2,4,6",
    8: "0,2,4,6,8,10,12,14",
}
limits = [1, 2, 4, 8, 16, 32]
repeats = 5
time_file = Path("build/benchmark-time.txt")


def measure(load_type, cpu_count, limit):
    subprocess.run(
        [
            "/usr/bin/time", "-f", "%e %U %S", "-o", str(time_file),
            "taskset", "-c", cpu_sets[cpu_count],
            "./build/job-scheduler", f"experiments/{load_type}.ini",
            "--max-parallel", str(limit),
        ],
        stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL,
        check=True,
    )
    return time_file.read_text().strip().replace(".", ",").split()


with open("experiments/results.csv", "w", newline="", encoding="utf-8") as file:
    writer = csv.writer(file, delimiter=";")
    writer.writerow(["load_type", "cpu_count", "max_parallel", "run",
                     "real", "user", "sys"])

    for load_type in ["cpu", "sleep"]:
        for cpu_count in cpu_sets:
            for limit in limits:
                print(f"{load_type}: CPU={cpu_count}, N={limit}", flush=True)

                measure(load_type, cpu_count, limit)

                for run in range(1, repeats + 1):
                    times = measure(load_type, cpu_count, limit)
                    writer.writerow([load_type, cpu_count, limit, run, *times])
                    file.flush()
