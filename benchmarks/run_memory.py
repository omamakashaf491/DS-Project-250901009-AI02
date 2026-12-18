import subprocess, sys

# Runs memory_bench once per (size, structure), each in its own process,
# so one structure's memory can never affect another's measurement.
exe = sys.argv[1] if len(sys.argv) > 1 else "memory_bench.exe"
data = "data/subscribers_100k.csv"
out = "benchmarks/memory.csv"

with open(out, "w") as f:
    f.write("structure,n,peak_process_mb,structure_mb\n")

for n in (10000, 25000, 50000, 100000):
    for s in ("linked_list", "hash_table", "avl_tree"):
        subprocess.run([exe, s, str(n), data, out], check=True)

print("Saved", out)