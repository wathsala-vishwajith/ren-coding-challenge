#include <iostream>
#include <fstream>
#include <sstream>
#include "graph.h"

int main(int argc, char* argv[]) {
    if(argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>" << std::endl;
        return 1;
    }

    std::string filename = argv[1];
    std::ifstream file(filename);
    if(!file.is_open()) {
        std::cerr << "Error opening file: " << filename << std::endl;
        return 1;
    }

    Graph g(false, true); // Create an unweighted, directed graph adjencency list by default

    std::string line;
    while(std::getline(file, line)) {
        std::stringstream ss(line);
        int u, v;
        char comma;
        if(ss >> u >> comma >> v) {
            g.addEdge(u, v);
        }
    }
    std::cout << "Graph representation:" << std::endl;
    g.displayStats();
    return 0;
}