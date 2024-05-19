//
// Created by miguel on 08-05-2024.
//

#ifndef PROJETO_DA_2_SOLVER_H
#define PROJETO_DA_2_SOLVER_H


#include <unordered_map>
#include "../data_structures/Graph.h"

using namespace std;
/**
 * @brief Class that have all the possible solutions for the TSP problem
 */
class Solver {
public:
    double bestCost;
    vector<Vertex<string>*> bestPath;
    Solver();
    double tspBacktracking(Graph <string>* graph );
    void backtrackingDfs(Graph<string>* graph, Vertex<string>* current, double cost, vector<Vertex<string>*> &path);

    double getDistance(Graph<string> *graph, const vector<string> &path);

    void triangularDfs(vector<Edge<string>*>& mst, Vertex<string>* vertex, unordered_map<string, bool>& visited, vector<string>& preorder);

    double triangularApproximation(Graph<string> *graph);

    pair<vector<std::string>, double> greedyHeuristic(Graph<string> *graph);

    double getCost(Graph<string> *graph, const vector<string> &path);

    vector<string> getNeighbor(const vector<string> &path);

    double acceptanceProbability(double currentCost, double newCost, double temperature);

    pair<vector<std::string>, double> simulatedAnnealing(Graph<string> *graph);

    double haversine(double lat1, double lon1, double lat2, double lon2);

    double calculateTotalDistance(vector<string>& path, Graph<string>* graph);
    vector<Edge<string>*> findMinWeightPMatching(Graph<string>* graph, const vector<string>& odd_degree_vertices);
    vector<string> EulerianTour(string source, Graph<string>* graph);
    void tsp_cristopher(Graph<string>* graph, string source);
};


#endif //PROJETO_DA_2_SOLVER_H
