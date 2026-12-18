import csv
from collections import defaultdict
from pathlib import Path
from statistics import mean

directory = Path(__file__).resolve().parent
output = directory / "processed"
cpu_counts = [1, 2, 4, 8]
limits = [1, 2, 4, 8, 16, 32]

groups = defaultdict(list)

with (directory / "results.csv").open(encoding="utf-8-sig", newline="") as file:
    for row in csv.DictReader(file, delimiter=";"):
        key = row["load_type"], int(row["cpu_count"]), int(row["max_parallel"])
        times = [float(row[name].replace(",", ".")) for name in ("real", "user", "sys")]
        groups[key].append(times)

summary = {}

for key, runs in sorted(groups.items()):
    real, user, system = zip(*runs)

    summary[key] = {
        "real": mean(real),
        "user": mean(user),
        "sys": mean(system),
    }

for (load_type, cpu_count, limit), stats in summary.items():
    baseline = summary[load_type, cpu_count, 1]["real"]
    stats["speedup"] = baseline / stats["real"]
    stats["cpu_usage"] = (stats["user"] + stats["sys"]) / stats["real"]

output.mkdir(exist_ok=True)


def write_csv(filename, headers, rows):
    with (output / filename).open("w", encoding="utf-8-sig", newline="") as file:
        writer = csv.writer(file, delimiter=";")
        writer.writerow(headers)

        for row in rows:
            writer.writerow([
                f"{value:.3f}".replace(".", ",") if isinstance(value, float) else value
                for value in row
            ])


write_csv(
    "summary.csv",
    ["Тип нагрузки", "P", "N", "Real, с", "User, с", "Sys, с",
     "Ускорение", "Среднее число занятых CPU"],
    (
        [*key, stats["real"], stats["user"], stats["sys"],
         stats["speedup"], stats["cpu_usage"]]
        for key, stats in summary.items()
    ),
)

write_csv(
    "speedup.csv",
    ["N", "Фактическое ускорение", "Идеальное ускорение"],
    ([n, summary["cpu", 8, n]["speedup"], min(n, 8)] for n in limits),
)

write_csv(
    "cpu_count.csv",
    ["N", *[f"P = {p}" for p in cpu_counts]],
    ([n, *[summary["cpu", p, n]["real"] for p in cpu_counts]] for n in limits),
)

write_csv(
    "load_comparison.csv",
    ["N", "CPU (P = 1)", "Sleep (P = 1)", "CPU (P = 8)", "Sleep (P = 8)"],
    (
        [n, *[summary[load, p, n]["speedup"]
              for p in (1, 8) for load in ("cpu", "sleep")]]
        for n in limits
    ),
)

write_csv(
    "cpu_usage.csv",
    ["N", "CPU (P = 8)", "Sleep (P = 8)"],
    ([n, *[summary[load, 8, n]["cpu_usage"] for load in ("cpu", "sleep")]]
     for n in limits),
)

print(f"CSV files saved to {output}")
