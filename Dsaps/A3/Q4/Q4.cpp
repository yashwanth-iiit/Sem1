#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
#include <set>
#include <climits>

using namespace std;

class Graph {
private:
    int V;
    bool isDirected;
    vector<vector<pair<int, int>>> adj; // {neighbor, weight}
    
    // DFS helper for cycle detection in undirected
    bool hasCycleUndirectedUtil(int v, vector<bool>& visited, int parent) {
        visited[v] = true;
        
        for (auto& edge : adj[v]) {
            int u = edge.first;
            if (!visited[u]) {
                if (hasCycleUndirectedUtil(u, visited, v))
                    return true;
            } else if (u != parent) {
                return true;
            }
        }
        return false;
    }
    
    // DFS helper for cycle detection in directed
    bool hasCycleDirectedUtil(int v, vector<int>& color) {
        color[v] = 1; // Gray (being processed)
        
        for (auto& edge : adj[v]) {
            int u = edge.first;
            if (color[u] == 1) return true; // Back edge
            if (color[u] == 0 && hasCycleDirectedUtil(u, color))
                return true;
        }
        
        color[v] = 2; // Black (processed)
        return false;
    }
    
    // DFS for topological sort
    void topologicalSortUtil(int v, vector<bool>& visited, stack<int>& stk) {
        visited[v] = true;
        
        // Process neighbors in reverse order for lexicographic result
        vector<int> neighbors;
        for (auto& edge : adj[v]) {
            neighbors.push_back(edge.first);
        }
        sort(neighbors.begin(), neighbors.end(), greater<int>());
        
        for (int u : neighbors) {
            if (!visited[u])
                topologicalSortUtil(u, visited, stk);
        }
        
        stk.push(v);
    }
    
    // DFS for Kosaraju's - first pass
    void fillOrder(int v, vector<bool>& visited, stack<int>& stk) {
        visited[v] = true;
        
        for (auto& edge : adj[v]) {
            if (!visited[edge.first])
                fillOrder(edge.first, visited, stk);
        }
        
        stk.push(v);
    }
    
    // DFS for Kosaraju's - second pass
    void collectSCC(int v, vector<bool>& visited, vector<int>& component) {
        visited[v] = true;
        component.push_back(v);
        
        for (auto& edge : adj[v]) {
            if (!visited[edge.first])
                collectSCC(edge.first, visited, component);
        }
    }
    
    Graph getTranspose() {
        Graph g(V, isDirected);
        for (int v = 0; v < V; v++) {
            for (auto& edge : adj[v]) {
                g.adj[edge.first].push_back({v, edge.second});
            }
        }
        return g;
    }

public:
    Graph(int vertices, bool directed) : V(vertices), isDirected(directed) {
        adj.resize(V);
    }
    
    void addEdge(int u, int v, int w = 1) {
        adj[u].push_back({v, w});
        if (!isDirected) {
            adj[v].push_back({u, w});
        }
        // Sort for lexicographic order
        sort(adj[u].begin(), adj[u].end());
        if (!isDirected) sort(adj[v].begin(), adj[v].end());
    }
    
    int addVertex() {
        adj.push_back(vector<pair<int, int>>());
        return V++;
    }
    
    // BFS - lexicographically smallest order
    void bfs(int start) {
        vector<bool> visited(V, false);
        priority_queue<int, vector<int>, greater<int>> pq; // Min heap for lex order
        
        pq.push(start);
        visited[start] = true;
        
        bool first = true;
        while (!pq.empty()) {
            int v = pq.top();
            pq.pop();
            
            if (!first) cout << " ";
            cout << v;
            first = false;
            
            for (auto& edge : adj[v]) {
                int u = edge.first;
                if (!visited[u]) {
                    visited[u] = true;
                    pq.push(u);
                }
            }
        }
        cout << "\n";
    }
    
    // DFS - lexicographically smallest order
    void dfs(int start) {
        vector<bool> visited(V, false);
        stack<int> stk;
        vector<int> result;
        
        stk.push(start);
        
        while (!stk.empty()) {
            int v = stk.top();
            stk.pop();
            
            if (visited[v]) continue;
            visited[v] = true;
            result.push_back(v);
            
            // Push neighbors in reverse order for lex order
            vector<int> neighbors;
            for (auto& edge : adj[v]) {
                if (!visited[edge.first])
                    neighbors.push_back(edge.first);
            }
            sort(neighbors.rbegin(), neighbors.rend());
            
            for (int u : neighbors) {
                stk.push(u);
            }
        }
        
        for (int i = 0; i < result.size(); i++) {
            if (i > 0) cout << " ";
            cout << result[i];
        }
        cout << "\n";
    }
    
    // Cycle detection
    bool hasCycle() {
        if (isDirected) {
            vector<int> color(V, 0); // 0=white, 1=gray, 2=black
            for (int i = 0; i < V; i++) {
                if (color[i] == 0) {
                    if (hasCycleDirectedUtil(i, color))
                        return true;
                }
            }
            return false;
        } else {
            vector<bool> visited(V, false);
            for (int i = 0; i < V; i++) {
                if (!visited[i]) {
                    if (hasCycleUndirectedUtil(i, visited, -1))
                        return true;
                }
            }
            return false;
        }
    }
    
    // Bipartiteness check (undirected only)
    bool isBipartite() {
        if (isDirected) return false;
        
        vector<int> side(V, -1);
        bool is_bipartite = true;
        queue<int> q;
        
        for (int st = 0; st < V; ++st) {
            if (side[st] == -1) {
                q.push(st);
                side[st] = 0;
                while (!q.empty()) {
                    int v = q.front();
                    q.pop();
                    for (auto& edge : adj[v]) {
                        int u = edge.first;
                        if (side[u] == -1) {
                            side[u] = side[v] ^ 1;
                            q.push(u);
                        } else {
                            is_bipartite &= side[u] != side[v];
                        }
                    }
                }
            }
        }
        
        return is_bipartite;
    }
    
    // Connected components / SCCs
    int countComponents() {
        if (!isDirected) {
            // Regular connected components
            vector<bool> visited(V, false);
            int count = 0;
            
            for (int i = 0; i < V; i++) {
                if (!visited[i]) {
                    count++;
                    queue<int> q;
                    q.push(i);
                    visited[i] = true;
                    
                    while (!q.empty()) {
                        int v = q.front();
                        q.pop();
                        
                        for (auto& edge : adj[v]) {
                            if (!visited[edge.first]) {
                                visited[edge.first] = true;
                                q.push(edge.first);
                            }
                        }
                    }
                }
            }
            return count;
        } else {
            // Strongly connected components using Kosaraju
            stack<int> stk;
            vector<bool> visited(V, false);
            
            for (int i = 0; i < V; i++) {
                if (!visited[i])
                    fillOrder(i, visited, stk);
            }
            
            Graph gr = getTranspose();
            fill(visited.begin(), visited.end(), false);
            
            int count = 0;
            while (!stk.empty()) {
                int v = stk.top();
                stk.pop();
                
                if (!visited[v]) {
                    vector<int> component;
                    gr.collectSCC(v, visited, component);
                    count++;
                }
            }
            
            return count;
        }
    }
    
    // Dijkstra's shortest path
    void dijkstra(int src, int dest) {
        vector<long long> dist(V, LLONG_MAX);
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
        
        dist[src] = 0;
        pq.push({0, src});
        
        while (!pq.empty()) {
            long long d = pq.top().first;
            int v = pq.top().second;
            pq.pop();
            
            if (d > dist[v]) continue;
            
            for (auto& edge : adj[v]) {
                int u = edge.first;
                int w = edge.second;
                
                if (dist[v] + w < dist[u]) {
                    dist[u] = dist[v] + w;
                    pq.push({dist[u], u});
                }
            }
        }
        
        if (dist[dest] == LLONG_MAX) {
            cout << "-1\n";
        } else {
            cout << dist[dest] << "\n";
        }
    }
    
    // Kosaraju's algorithm - print all SCCs
    void printSCCs() {
        stack<int> stk;
        vector<bool> visited(V, false);
        
        for (int i = 0; i < V; i++) {
            if (!visited[i])
                fillOrder(i, visited, stk);
        }
        
        Graph gr = getTranspose();
        fill(visited.begin(), visited.end(), false);
        
        vector<vector<int>> sccs;
        while (!stk.empty()) {
            int v = stk.top();
            stk.pop();
            
            if (!visited[v]) {
                vector<int> component;
                gr.collectSCC(v, visited, component);
                sort(component.begin(), component.end());
                sccs.push_back(component);
            }
        }
        
        // Sort SCCs lexicographically
        sort(sccs.begin(), sccs.end());
        
        for (auto& scc : sccs) {
            for (int i = 0; i < scc.size(); i++) {
                if (i > 0) cout << " ";
                cout << scc[i];
            }
            cout << "\n";
        }
    }
    
    // Topological sort
    void topologicalSort() {
        vector<bool> visited(V, false);
        stack<int> stk;
        
        for (int i = 0; i < V; i++) {
            if (!visited[i])
                topologicalSortUtil(i, visited, stk);
        }
        
        bool first = true;
        while (!stk.empty()) {
            if (!first) cout << " ";
            cout << stk.top();
            stk.pop();
            first = false;
        }
        cout << "\n";
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int isDirected, V, E;
    cin >> isDirected >> V >> E;
    
    Graph g(V, isDirected);
    
    for (int i = 0; i < E; i++) {
        int u, v, w = 1;
        cin >> u >> v;
        if (cin.peek() != '\n') {
            cin >> w;
        }
        g.addEdge(u, v, w);
    }
    
    int Q;
    cin >> Q;
    
    while (Q--) {
        int type;
        cin >> type;
        
        if (type == 0) {
            int s;
            cin >> s;
            g.bfs(s);
        } else if (type == 1) {
            int s;
            cin >> s;
            g.dfs(s);
        } else if (type == 2) {
            cout << (g.hasCycle() ? 1 : 0) << "\n";
        } else if (type == 3) {
            cout << (g.isBipartite() ? 1 : 0) << "\n";
        } else if (type == 4) {
            cout << g.countComponents() << "\n";
        } else if (type == 5) {
            int s, t;
            cin >> s >> t;
            g.dijkstra(s, t);
        } else if (type == 6) {
            g.printSCCs();
        } else if (type == 7) {
            g.topologicalSort();
        } else if (type == 8) {
            int u, v, w = 1;
            cin >> u >> v;
            if (cin.peek() != '\n') {
                cin >> w;
            }
            g.addEdge(u, v, w);
        } else if (type == 9) {
            int newVertex = g.addVertex();
            cout << newVertex << "\n";
        }
    }
    
    return 0;
}