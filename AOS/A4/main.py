from pyspark.sql import SparkSession
spark = SparkSession.builder.appName("FirstApp").getOrCreate()

sc = spark.sparkContext

#load log file
log_rdd = sc.textFile("logs.txt")

#Q1 : RAG Construction and Graph Statistics
def parser(ln):
    parts = ln.split(" ")
    _, _, lvl, a, b = parts
    if lvl == "WAIT" or lvl == "HOLD":
        return (a,b)
    else:
        return None
    
edges_rdd = log_rdd.map(parser).filter(lambda x: x is not None).distinct()
edges_rdd.cache()

process_nodes = edges_rdd.filter(lambda x: x[0].startswith("P") or x[1].startswith("P"))
resource_nodes = edges_rdd.filter(lambda x: x[0].startswith("R") or x[1].startswith("R"))

unique_processes = set([x for x,y in edges_rdd.collect() if x.startswith("P")] +
                       [y for x,y in edges_rdd.collect() if y.startswith("P")])
unique_resources = set([x for x,y in edges_rdd.collect() if x.startswith("R")] +
                       [y for x,y in edges_rdd.collect() if y.startswith("R")])

print(len(unique_processes))
print(len(unique_resources))
print(edges_rdd.count())


#Q2 : Deadlock Detection using Cycle Detection

paths = edges_rdd.map(lambda x: (x[0], [x[1]]))

max_length = 25
all_cycles = []

for i in range(max_length):
    extended = paths.flatMap(lambda p:[(p[1][-1], ([p[0], p[1]]))])\
        .join(edges_rdd)\
        .map(lambda x: (x[1][0][0], x[1][0][0]+[x[1][1]]))\
        .filter(lambda p: len(p[1]) <= max_length)
    
    cycles = extended.filter(lambda p: p[0] == p[1][-1])
    found = cycles.map(lambda c: c[1]).distinct().collect()
    all_cycles.extend(found)

    paths = extended

unique_cycles = [tuple(cycle) for cycle in set(tuple(c) for c in all_cycles)]
unique_cycles.sort(key=lambda x: (len(x), x))

processes_in_deadlocks = sorted({node for cycle in unique_cycles for node in cycle if node.startswith("P")})
print(len(processes_in_deadlocks))
print(" ".join(processes_in_deadlocks))


from datetime import datetime

# Parse log again with timestamps
def parse_log(line):
    parts = line.split()
    timestamp = datetime.strptime(parts[0], "%Y-%m-%d")
    level, a, b = parts[2], parts[3], parts[4]
    if level == "WAIT":
        edge = (a, b)
    else:
        edge = (a, b)
    return (edge, timestamp)

log_with_time = log_rdd.map(parse_log)
edge_time = log_with_time.reduceByKey(lambda t1, t2: max(t1, t2))  # last seen time per edge

cycle_times = []
for cycle in unique_cycles:
    edge_timestamps = []
    for i in range(len(cycle) - 1):
        e = (cycle[i], cycle[i+1])
        t = edge_time.lookup(e)
        if t:
            edge_timestamps.append(t[0])
    if edge_timestamps:
        cycle_times.append(max(edge_timestamps))  # last edge time

from collections import Counter
timeline = Counter([t.date() for t in cycle_times])
for date, count in sorted(timeline.items()):
    print(date, count)



import time
start = time.time()
# --- Q2 code here ---
end = time.time()
print(round(end - start, 2))  # execution time in seconds
