#include "graph.h"
#include <iostream>
#include <climits>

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
            adjListWeighted[u].push_back({v, weight});
            if(!isDirected){
                adjListWeighted[v].push_back({u, weight});
            }
        }else{
            if(needed > (int)adjListUnweighted.size()){
                size_t newCapacity = adjListUnweighted.empty() ? 1 : adjListUnweighted.size();
                while((int)newCapacity < needed) newCapacity *= 2;
                adjListUnweighted.resize(newCapacity);
            }
            adjListUnweighted[u].push_back(v);
            if(!isDirected){
                adjListUnweighted[v].push_back(u);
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