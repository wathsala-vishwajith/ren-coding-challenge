#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <list>
#include <utility>
#include <algorithm> 

class Graph {
    private:
        int V; // Number of vertices
        bool isWeighted; // Whether the graph is weighted
        bool useMatrix; // Whether to use an adjacency matrix or adjacency list
        bool isDirected; // Whether the graph is directed

        //containers for all the representations 
        
        // adjacency list
        std::vector<std::vector<int>> adjListUnweighted; // unweighted adjacency list
        std::vector<std::vector<std::pair<int, int>>> adjListWeighted; // weighted adjacency list

        // adjacency matrix
        std::vector<std::vector<int>> adjMatrix; // adjacency matrix

        // in-degree and out-degree
        std::vector<int> inDegree;
        std::vector<int> outDegree;

        // DAG detection
        bool dfsHasCycle(int u, std::vector<int>& color);

        // PageRank
        std::vector<bool> nodeExists;  // nodeExists[i] = true if node i appeared in any addEdge call
        //because since we resize the nodes with buffer we need to have the count of actual nodes.

        public:
            Graph(int V, bool isWeighted = false, bool useMatrix = false, bool isDirected = false);
            Graph(bool isWeighted = false, bool isDirected = false);
            ~Graph();
            void addEdge(int u, int v, int weight = 1);
            void display();
            void displayStats();
            int getMaxInDegree();
            int getMaxOutDegree();
            bool isDAG();
            std::pair<double, double> pageRank(int iterations, double d);

};

#endif