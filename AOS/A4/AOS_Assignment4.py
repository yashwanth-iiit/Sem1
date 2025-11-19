from pyspark import SparkContext, SparkConf
from datetime import datetime
import sys
import time
import re

def parse_line(line):
    """Parse log line handling both tabs and spaces"""
    parts = re.split(r'\s+', line.strip())
    
    if len(parts) < 4:
        return None
    
    if len(parts) == 4:
        timestamp = parts[0]
        level = parts[1]
        process = parts[2]
        resource = parts[3]
    elif len(parts) >= 5:
        timestamp = parts[0]
        level = parts[2]
        process = parts[3]
        resource = parts[4]
    else:
        return None
    
    return (timestamp, level.upper(), process.strip(), resource.strip())

def create_edges(record):
    """Create directed edges based on WAIT/HOLD events"""
    timestamp, level, process, resource = record
    if level == 'WAIT':
        return [(process, resource, timestamp)]
    elif level == 'HOLD':
        return [(resource, process, timestamp)]
    return []

def detect_cycles_distributed(edges_rdd, max_iterations=25):
    """Distributed cycle detection using iterative path propagation"""
    
    # Get unique edges as (src, dst) pairs
    edges = edges_rdd.map(lambda x: (x[0], x[1])).distinct().cache()
    
    # Initialize paths: each node starts with a path containing only itself
    # Format: (current_node, (path_list, path_start_node))
    all_nodes = edges.flatMap(lambda x: [x[0], x[1]]).distinct()
    paths = all_nodes.map(lambda node: (node, ([node], node)))
    
    detected_cycles = []
    
    for iteration in range(max_iterations):
        # Join paths with edges to extend them
        # paths: (node, (path, start))
        # edges: (src, dst)
        # Join on node == src to extend paths
        extended = paths.join(edges)  # (node, ((path, start), dst))
        
        # Process extended paths
        def process_extension(item):
            node, ((path, start), next_node) = item
            
            # Check if we've completed a cycle
            if next_node == start and len(path) > 1:
                # Found a cycle!
                return [('CYCLE', tuple(path))]
            
            # Check if we're creating a loop (but not back to start)
            if next_node in path:
                return []  # Discard to avoid infinite loops
            
            # Extend the path
            new_path = path + [next_node]
            return [(next_node, (new_path, start))]
        
        new_paths = extended.flatMap(process_extension).cache()
        
        # Collect cycles found in this iteration
        cycles_this_iter = new_paths.filter(lambda x: x[0] == 'CYCLE') \
                                     .map(lambda x: x[1]) \
                                     .collect()
        
        if cycles_this_iter:
            detected_cycles.extend(cycles_this_iter)
        
        # Keep only non-cycle paths for next iteration
        paths = new_paths.filter(lambda x: x[0] != 'CYCLE')
        
        # Check if we have any paths left to process
        if paths.isEmpty():
            break
        
        paths = paths.cache()
    
    # Normalize and deduplicate cycles
    unique_cycles = set()
    for cycle in detected_cycles:
        if len(cycle) > 1:
            # Normalize: rotate to start with minimum element
            min_val = min(cycle)
            min_idx = cycle.index(min_val)
            normalized = cycle[min_idx:] + cycle[:min_idx]
            unique_cycles.add(normalized)
    
    # Sort by length, then lexicographically
    sorted_cycles = sorted(list(unique_cycles), key=lambda c: (len(c), c))
    return sorted_cycles

def compute_degrees(edges_rdd):
    """Compute in-degree and out-degree for all nodes"""
    unique_edges = edges_rdd.map(lambda x: (x[0], x[1])).distinct()
    
    indegree = unique_edges.map(lambda x: (x[1], 1)).reduceByKey(lambda a, b: a + b)
    outdegree = unique_edges.map(lambda x: (x[0], 1)).reduceByKey(lambda a, b: a + b)
    return indegree, outdegree

if __name__ == '__main__':
    if len(sys.argv) != 3:
        print('Usage: spark-submit AOS_Assignment4.py <log_file> <num_cores>')
        sys.exit(1)

    log_file = sys.argv[1]
    num_cores = sys.argv[2]

    conf = SparkConf().setAppName('DeadlockDetection').setMaster(f'local[{num_cores}]')
    sc = SparkContext(conf=conf)
    sc.setLogLevel("ERROR")

    # Open output file
    output_file = open('output.txt', 'w')

    # Read and parse logs
    logs = sc.textFile(log_file)
    parsed = logs.map(parse_line).filter(lambda x: x is not None)
    
    # Create edges with deduplication
    edges_rdd = parsed.flatMap(create_edges) \
        .map(lambda x: ((x[0], x[1]), x[2])) \
        .reduceByKey(lambda a, b: min(a, b)) \
        .map(lambda x: (x[0][0], x[0][1], x[1]))
    
    edges_rdd.cache()
    
    # Q1.2: Extract unique processes and resources
    processes = edges_rdd.flatMap(lambda x: [x[0], x[1]]) \
        .filter(lambda x: x.startswith('P')) \
        .distinct()
    
    resources = edges_rdd.flatMap(lambda x: [x[0], x[1]]) \
        .filter(lambda x: x.startswith('R')) \
        .distinct()
    
    total_processes = processes.count()
    total_resources = resources.count()
    total_edges = edges_rdd.map(lambda x: (x[0], x[1])).distinct().count()
    
    output_file.write(f"{total_processes}\n")
    output_file.write(f"{total_resources}\n")
    output_file.write(f"{total_edges}\n")
    
    # Q2: Distributed Cycle Detection
    start_time = time.time()
    cycles = detect_cycles_distributed(edges_rdd)
    end_time = time.time()
    exec_time = end_time - start_time
    
    output_file.write(f"{exec_time:.2f}\n")
    
    # Q2.2: Print number of cycles and cycle details
    output_file.write(f"{len(cycles)}\n")
    for cycle in cycles:
        output_file.write(' '.join(cycle) + '\n')
    
    # Q2.3: Processes involved in deadlocks
    processes_in_cycles = sorted(set([node for cycle in cycles for node in cycle if node.startswith('P')]))
    output_file.write(f"{len(processes_in_cycles)}\n")
    if processes_in_cycles:
        output_file.write(' '.join(processes_in_cycles) + '\n')
    
    # Q3.1: Deadlock formation timeline
    if cycles:
        edge_dict = edges_rdd.map(lambda x: ((x[0], x[1]), x[2])).collectAsMap()
        cycle_dates = []
        
        for cycle in cycles:
            timestamps = []
            for i in range(len(cycle)):
                next_i = (i + 1) % len(cycle)
                edge_key = (cycle[i], cycle[next_i])
                if edge_key in edge_dict:
                    timestamps.append(datetime.strptime(edge_dict[edge_key], '%Y-%m-%d'))
            
            if timestamps:
                latest = max(timestamps).strftime('%Y-%m-%d')
                cycle_dates.append(latest)
        
        if cycle_dates:
            date_counts = sc.parallelize(cycle_dates) \
                .map(lambda x: (x, 1)) \
                .reduceByKey(lambda a, b: a + b) \
                .sortByKey() \
                .collect()
            
            for date, count in date_counts:
                output_file.write(f"{date} {count}\n")
    
    # Q4: Graph Structure Analysis
    indegree, outdegree = compute_degrees(edges_rdd)
    
    # Top 5 resources by in-degree
    top_resources = indegree.filter(lambda x: x[0].startswith('R')) \
        .sortBy(lambda x: (-x[1], x[0])) \
        .take(5)
    
    for resource, degree in top_resources:
        output_file.write(f"{resource} {degree}\n")
    
    # Top 5 processes by out-degree
    top_processes = outdegree.filter(lambda x: x[0].startswith('P')) \
        .sortBy(lambda x: (-x[1], x[0])) \
        .take(5)
    
    for process, degree in top_processes:
        output_file.write(f"{process} {degree}\n")
    
    # Close output file
    output_file.close()
    
    print("Results written to output.txt")
    
    sc.stop()