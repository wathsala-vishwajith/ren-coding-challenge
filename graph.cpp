#include "graph.h"
#include <iostream>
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
    std::cout << "Max in-degree: " << getMaxInDegree() << std::endl;
    std::cout << "Max out-degree: " << getMaxOutDegree() << std::endl;
    std::cout << "Is DAG: " << (isDAG() ? "true" : "false") << std::endl;
    std::cout << "PageRank max: " << pageRank(20, 0.85).first << std::endl;
    std::cout << "PageRank min: " << pageRank(20, 0.85).second << std::endl;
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
    // Step 1: collect only the real node IDs (those that appeared in at least one edge)
    std::vector<int> nodes;
    for (int i = 0; i < (int)nodeExists.size(); i++)
        if (nodeExists[i]) nodes.push_back(i);
    int N = (int)nodes.size();

    if (N == 0) return {0.0, 0.0};

    // Step 2: build compact index map  original_id → [0, N-1]
    std::vector<int> nodeIndex(V, -1);
    for (int idx = 0; idx < N; idx++)
        nodeIndex[nodes[idx]] = idx;

    
    std::vector<std::vector<double>> M(N, std::vector<double>(N, 0.0));

    for (int idx = 0; idx < N; idx++) {
        int u      = nodes[idx];
        int outdeg = outDegree[u];

        if (outdeg == 0) {
            // dangling node: teleport to all nodes with equal probability
            for (int j = 0; j < N; j++)
                M[idx][j] = 1.0 / N;
        } else {
            for (int v : adjListUnweighted[u]) {
                int j = nodeIndex[v];
                if (j >= 0)
                    M[idx][j] += 1.0 / outdeg;  // += handles duplicate edges safely
            }
        }
    }

    // Step 4: power iteration with ping-pong vectors
    std::vector<double> pr_old(N, 1.0 / N);
    std::vector<double> pr_new(N, 0.0);

    for (int iter = 0; iter < iterations; iter++) {
        for (int j = 0; j < N; j++) {
            double incoming = 0.0;
            for (int i = 0; i < N; i++)
                incoming += M[i][j] * pr_old[i];
            pr_new[j] = (1.0 - d) / N + d * incoming; // (1.0 - d) / N is the teleportation probability, d * incoming is the contribution from the incoming nodes
        }
        std::swap(pr_old, pr_new);  // O(1) swap; pr_old now holds the fresh ranks
    }

    double pr_max = *std::max_element(pr_old.begin(), pr_old.end());
    double pr_min = *std::min_element(pr_old.begin(), pr_old.end());
    return {pr_max, pr_min};
}