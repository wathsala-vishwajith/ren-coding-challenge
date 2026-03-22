#include "graph.h"
#include <iostream>
#include <iomanip>
#include <climits>
#include <algorithm>

const int INF = INT_MAX;

Graph::Graph(int V, bool isWeighted, bool useMatrix, bool isDirected) {
    this->V = V; 
    this->isWeighted = isWeighted;
    this->useMatrix = useMatrix;
    this->isDirected = isDirected;

    if(useMatrix){
        //use the matrix V x V
        //weighted matrix use INF to fill the edges, else fill it with 0
        int initValue = isWeighted ? INF : 0; 
        adjMatrix.resize(V, std::vector<int>(V, initValue));

    }else{
        //use the list
        if(isWeighted){
            adjListWeighted.resize(V);
        }else{
            adjListUnweighted.resize(V);
        }
    }
}

// Constructor for when the number of vertices is not known at initialization
Graph::Graph(bool isWeighted, bool isDirected) {
    this->V = 0; 
    this->isWeighted = isWeighted;
    this->useMatrix = false;
    this->isDirected = isDirected;
}

Graph::~Graph() {}

void Graph::addEdge(int u, int v, int weight) {
    if(useMatrix){
        adjMatrix[u][v]= weight;
        if(!isDirected){
            adjMatrix[v][u] = weight;
        }
    }else{
        int needed = std::max(u, v) + 1;
        if(isWeighted){
            if(needed > (int)adjListWeighted.size()){
                size_t newCapacity = adjListWeighted.empty() ? 1 : adjListWeighted.size();
                while((int)newCapacity < needed) newCapacity *= 2;
                adjListWeighted.resize(newCapacity);
            }

            // resize in-degree and out-degree
            if(needed > (int)inDegree.size()){
                inDegree.resize(needed,0);
                outDegree.resize(needed,0);
            }

            // track real nodes (must happen on every addEdge, not just on resize)
            if(needed > (int)nodeExists.size())
                nodeExists.resize(needed, false);
            nodeExists[u] = true;
            nodeExists[v] = true;

            // increment in-degree and out-degree
            inDegree[v]++;
            outDegree[u]++;

            adjListWeighted[u].push_back({v, weight});
            if(!isDirected){
                adjListWeighted[v].push_back({u, weight});
                inDegree[u]++;
                outDegree[v]++;
            }
        }else{
            if(needed > (int)adjListUnweighted.size()){
                size_t newCapacity = adjListUnweighted.empty() ? 1 : adjListUnweighted.size();
                while((int)newCapacity < needed) newCapacity *= 2;
                adjListUnweighted.resize(newCapacity);
            }
            // resize in-degree and out-degree
            if(needed > (int)inDegree.size()){
                inDegree.resize(needed,0);
                outDegree.resize(needed,0);
            }

            // track real nodes (must happen on every addEdge, not just on resize)
            if(needed > (int)nodeExists.size())
                nodeExists.resize(needed, false);
            nodeExists[u] = true;
            nodeExists[v] = true;
            // increment in-degree and out-degree
            inDegree[v]++;
            outDegree[u]++;

            adjListUnweighted[u].push_back(v);
            if(!isDirected){
                adjListUnweighted[v].push_back(u);
                inDegree[u]++;
                outDegree[v]++;
            }
        }
        if(needed > V){
            V = needed;
        }
    }
}

void Graph::display() {
    if(useMatrix){
        std::cout << "Adjacency Matrix:" << std::endl;
        for(int i = 0; i < V; i++){
            for(int j = 0; j < V; j++){
                if(adjMatrix[i][j] == INF){
                    std::cout << "INF ";
                }else{
                    std::cout << adjMatrix[i][j] << " ";
                }
            }
            std::cout << std::endl;
        }
    }else{
        if(isWeighted){
            std::cout << "Weighted Adjacency List:" << std::endl;
            for(int i = 0; i < V; i++){
                std::cout << i << ": ";
                for(auto& edge : adjListWeighted[i]){
                    std::cout << "(" << edge.first << ", " << edge.second << ") ";
                }
                std::cout << std::endl;
            }
        }else{
            std::cout << "Unweighted Adjacency List:" << std::endl;
            for(int i = 0; i < V; i++){
                std::cout << i << ": ";
                for(auto& neighbor : adjListUnweighted[i]){
                    std::cout << neighbor << " ";
                }
                std::cout << std::endl;
            }
        }
    }
}

void Graph::displayStats() {
    auto [pr_max, pr_min] = pageRank(20, 0.85);
    std::cout << "is_dag: "         << (isDAG() ? "true" : "false") << "\n";
    std::cout << "max_in_degree: "  << getMaxInDegree()  << "\n";
    std::cout << "max_out_degree: " << getMaxOutDegree() << "\n";
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "pr_max: " << pr_max << "\n";
    std::cout << "pr_min: " << pr_min << "\n";
}

// max in-degree
int Graph::getMaxInDegree() {
    int maxInDegree = 0;
    for(int i = 0; i < V; i++){
        if(inDegree[i] > maxInDegree){
            maxInDegree = inDegree[i];
        }
    }
    return maxInDegree;
}
    
// max out-degree
int Graph::getMaxOutDegree() {
    int maxOutDegree = 0;
    for(int i = 0; i < V; i++){
        if(outDegree[i] > maxOutDegree){
            maxOutDegree = outDegree[i];
        }
    }
    return maxOutDegree;
}

bool Graph::dfsHasCycle(int u, std::vector<int>& color) { //color is being passed by reference so that the changes are reflected in the caller
    color[u] = 1; // mark the node as being explored
    for(int v : adjListUnweighted[u]){
        if(color[v] == 1){ // if the neighbor is being explored, then there is a cycle
            return true;
        }
        if(color[v] == 0 && dfsHasCycle(v, color)){ // if the neighbor is not being explored, then recurse
            return true;
        }
        // if the neighbor is not being explored, then continue 
    }
    color[u] = 2; // mark the node as fully explored
    return false;
}

bool Graph::isDAG() {
    std::vector<int> color(V, 0); 
    for(int i = 0; i < V; i++){
        if(color[i] == 0 && dfsHasCycle(i, color)){
            return false;
        }
    }
    return true;
}

std::pair<double, double> Graph::pageRank(int iterations, double d) {
    // collect only real node IDs (those that appeared in at least one edge)
    std::vector<int> nodes;
    for (int i = 0; i < (int)nodeExists.size(); i++)
        if (nodeExists[i]) nodes.push_back(i);
    int N = (int)nodes.size();

    if (N == 0) return {0.0, 0.0};

    // build compact index map: original node ID → [0, N-1]
    std::vector<int> nodeIndex(V, -1);
    for (int idx = 0; idx < N; idx++)
        nodeIndex[nodes[idx]] = idx;

    // cache out-degrees in compact space to avoid sparse lookups in the hot loop
    std::vector<int> compactOutDeg(N);
    for (int idx = 0; idx < N; idx++)
        compactOutDeg[idx] = outDegree[nodes[idx]];

    std::vector<double> pr_old(N, 1.0 / N);
    std::vector<double> pr_new(N, 0.0);

    for (int iter = 0; iter < iterations; iter++) {
        std::fill(pr_new.begin(), pr_new.end(), 0.0);

        // single pass to accumulate total rank held by dangling nodes (out-degree 0)
        // avoids filling an entire matrix row per dangling node: O(D*N) → O(N)
        double dangling_sum = 0.0;
        for (int idx = 0; idx < N; idx++)
            if (compactOutDeg[idx] == 0)
                dangling_sum += pr_old[idx];

        // base value every node receives: random teleport + re-injected dangling mass
        double teleport = (1.0 - d) / N + d * dangling_sum / N;
        for (int j = 0; j < N; j++)
            pr_new[j] = teleport;

        // sparse push: each node distributes its rank along its outgoing edges
        // row-major traversal of the adjacency list — cache friendly, no dense matrix
        for (int idx = 0; idx < N; idx++) {
            if (compactOutDeg[idx] == 0) continue;
            double contribution = d * pr_old[idx] / compactOutDeg[idx];
            for (int v : adjListUnweighted[nodes[idx]]) {
                int j = nodeIndex[v];
                if (j >= 0)
                    pr_new[j] += contribution;
            }
        }

        std::swap(pr_old, pr_new);  // O(1) pointer swap; pr_old holds fresh ranks
    }

    double pr_max = *std::max_element(pr_old.begin(), pr_old.end());
    double pr_min = *std::min_element(pr_old.begin(), pr_old.end());
    return {pr_max, pr_min};
}