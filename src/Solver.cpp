//
// Created by miguel on 08-05-2024.
//

#include <cstdint>
#include "Solver.h"
#include <cmath>
#include <unordered_map>
#include <unordered_set>
#include <iostream>
#include <iomanip>
#include <queue>
#include <cfloat>
#include <stack>

#define R 6371.0

using namespace std;
/**
 * @brief Constructor of the Solver class
 */
Solver::Solver() {
    this->bestCost = INT32_MAX;
}
/**
 * @brief Method that performs a depth first search to find the best path for the TSP problem
 * @param graph Graph that contains the vertices and edges
 * @param current Current vertex
 * @param cost Current cost of the path
 * @param path Current path
 * @timecomplexity O(2^N) where N is the number of vertices in the graph
 * */
void Solver::backtrackingDfs(Graph<string>* graph, Vertex<string>* current, double cost, vector<Vertex<string>*> &path) {
    if(cost >= bestCost  || (path.size() != graph->getNumVertex() && current->isVisited() && current->getInfo() == "0")){
        return;
    }
    if(path.size() == graph->getNumVertex()){
        if(cost < bestCost && current->getInfo() == "0"){
            bestCost = cost;
            bestPath = path;
        }
        return;
    }
    for (auto neighbour: current->getAdj()) {
        if (neighbour->getDest()->isVisited())
            continue;
        neighbour->getDest()->setVisited(true);
        cost += neighbour->getWeight();
        path.push_back(neighbour->getDest());
        backtrackingDfs(graph, neighbour->getDest(), cost, path);
        neighbour->getDest()->setVisited(false);
        cost -= neighbour->getWeight();
        path.pop_back();
    }
}
/**
 * @brief Method that solves the TSP problem using backtracking
 * @param graph Graph that contains the vertices and edges
 * @return the cost of the best path
 * @timecomplexity O(2^N) where N is the number of vertices in the graph
 * */
double Solver::tspBacktracking(Graph<string>* graph) {
    vector<Vertex<string>*> path;
    backtrackingDfs(graph, graph->findVertex("0"), 0, path);
    cout << "Best cost: " << bestCost << "\n";
    cout << "Best path: 0 ";
    for (auto i : bestPath){
        cout << i->getInfo() << " ";
    }
    cout << "\n";
    return bestCost;
}


/**
 * @brief Method that calculates the distance between two points using the haversine formula
 * @param lat1 Latitude of the first point
 * @param lon1 Longitude of the first point
 * @param lat2 Latitude of the second point
 * @param lon2 Longitude of the second point
 * @return the distance between the two points
 * @timecomplexity O(1)
 * */
double Solver::haversine(double lat1, double lon1, double lat2, double lon2) {

    lat1 = lat1 * M_PI / 180;
    lon1 = lon1 * M_PI / 180;
    lat2 = lat2 * M_PI / 180;
    lon2 = lon2 * M_PI / 180;
    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;

    double a = pow(sin(dlat / 2), 2) + cos(lat1) * cos(lat2) * pow(sin(dlon / 2), 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    double distance = R * c;

    return distance;
}
/**
 * @brief Method that calculates the distance of a path
 * @param graph Graph that contains the vertices and edges
 * @param route Path to calculate the distance
 * @return the distance of the path
 * @timecomplexity O(N) where N is the number of vertices in the graph
 * */
double Solver::getDistance(Graph<string>* graph, const vector<string> &route) {
    double totalDistance = 0.0;
    for (int i = 0; i < route.size() - 1 ;i++) {
        string currentVertex = route[i];
        string nextVertex = route[i+1];
        if(!graph->edgeExists(currentVertex, nextVertex)){
            totalDistance += haversine(graph->findVertex(currentVertex)->getLatitude(), graph->findVertex(currentVertex)->getLongitude(),graph->findVertex(nextVertex)->getLatitude(),graph->findVertex(nextVertex)->getLongitude());
            continue;
        }
        else {
            Vertex<string> *vertex = graph->findVertex(currentVertex);
            for(auto edge: vertex->getAdj()){
                if(edge->getDest()->getInfo() == nextVertex){
                    totalDistance += edge->getWeight();
                    break;
                }
            }
        }
    }
    string lastVertex = route.back();
    if(!graph->edgeExists(lastVertex,route[0])){
        totalDistance += haversine(graph->findVertex(lastVertex)->getLatitude(), graph->findVertex(lastVertex)->getLongitude(),graph->findVertex(route[0])->getLatitude(),graph->findVertex(route[0])->getLongitude());
    }
    else{
        Vertex<string> *vertex = graph->findVertex(lastVertex);
        if (vertex != nullptr){
            for(auto edge: vertex->getAdj()){
                if(edge->getDest()->getInfo() == route[0]){
                    totalDistance += edge->getWeight();
                }
            }
        }
    }
    return totalDistance;
}
/**
 * @brief Method that solves the TSP problem using the triangular approximation heuristic
 * @param minimumSpanningTree Minimum spanning tree of the graph
 * @param currentVertex Current vertex
 * @param vertexVisitedStatus Map that contains the visited status of the vertices
 * @param traversalOrder Order of the vertices visited
 * @timecomplexity O(N) where N is the number of vertices in the graph
 * */
double Solver::triangularApproximation(Graph<string>* graph) {
    double totalDistance = 0.0;
    vector<Edge<string>*> minimumSpanningTree = graph->prim();

    unordered_map<string, bool> vertexVisitedStatus;
    vector<string> traversalOrder;
    triangularDfs(minimumSpanningTree, minimumSpanningTree[0]->getOrig(), vertexVisitedStatus, traversalOrder);

    cout << "Path: ";
    int count = 0;
    for(const auto& vertex : traversalOrder) {
        cout << vertex << " ";
        count++;
        if(count % 50 == 0) {
            cout << endl;
        }
    }
    cout <<"0" << endl;

    totalDistance = getDistance(graph, traversalOrder);
    cout << "Total Distance: " << fixed << setprecision(2) << totalDistance << endl;

    return totalDistance;
}
/**
 * @brief Method that performs a depth first search to find the best path for the TSP problem to be able to be used by triangular approximation heuristic
 * @param minimumSpanningTree Minimum spanning tree of the graph
 * @param currentVertex Current vertex
 * @param vertexVisitedStatus Map that contains the visited status of the vertices
 * @param traversalSequence Order of the vertices visited
 * @timecomplexity O(N) where N is the number of vertices in the graph
 * */
void Solver::triangularDfs(vector<Edge<string>*>& minimumSpanningTree, Vertex<string>* currentVertex, unordered_map<string, bool>& vertexVisitedStatus, vector<string>& traversalSequence) {
    vertexVisitedStatus[currentVertex->getInfo()] = true;
    traversalSequence.push_back(currentVertex->getInfo());
    for(auto edge: minimumSpanningTree){
        if(edge->getOrig()->getInfo() == currentVertex->getInfo() && !vertexVisitedStatus[edge->getDest()->getInfo()]){
            triangularDfs(minimumSpanningTree, edge->getDest(), vertexVisitedStatus, traversalSequence);
        }
    }
}

/**
 * @brief Method that solves the TSP problem using the greedy heuristic
 * @param graph Graph that contains the vertices and edges
 * @return the path of the best solution
 * @timecomplexity O(N^2) where N is the number of vertices in the graph
 * */
pair<vector<string>, double>  Solver::greedyHeuristic(Graph<string> *graph) {
    string currentVertex = "0";
    unordered_map<string, bool> visited;
    vector<string> path;
    double totalDistance = 0.0;

    path.push_back(currentVertex);
    visited[currentVertex] = true;

    while(path.size() < graph->getNumVertex()) {
        double minDistance = INT32_MAX;
        string closestVertex;
        for(auto edge: graph->findVertex(currentVertex)->getAdj()) {
            if(!visited[edge->getDest()->getInfo()] && edge->getWeight() < minDistance) {
                minDistance = edge->getWeight();
                closestVertex = edge->getDest()->getInfo();
            }
        }
        currentVertex = closestVertex;
        path.push_back(currentVertex);
        visited[currentVertex] = true;

        if(graph->edgeExists(path[path.size()-2], currentVertex)) {
            totalDistance += graph->findEdge(path[path.size()-2], currentVertex)->getWeight();
        } else {
            totalDistance += haversine(graph->findVertex(path[path.size()-2])->getLatitude(), graph->findVertex(path[path.size()-2])->getLongitude(), graph->findVertex(currentVertex)->getLatitude(), graph->findVertex(currentVertex)->getLongitude());
        }
    }
    path.push_back("0");

    if(graph->edgeExists(path[path.size()-2], "0")) {
        totalDistance += graph->findEdge(path[path.size()-2], "0")->getWeight();
    } else {
        totalDistance += haversine(graph->findVertex(path[path.size()-2])->getLatitude(), graph->findVertex(path[path.size()-2])->getLongitude(), graph->findVertex("0")->getLatitude(), graph->findVertex("0")->getLongitude());
    }

    return make_pair(path, totalDistance);
}

/**
 * @brief Method that calculates the cost of a path
 * @param graph Graph that contains the vertices and edges
 * @param path Path to calculate the cost
 * @return the cost of the path
 * @timecomplexity O(N) where N is the number of vertices in the graph
 * */
double Solver::getCost(Graph<string>* graph, const vector<string>& path) {

    return getDistance(graph, path);
}
/**
 * @brief Method that generates a neighbor of a path
 * @param path Path to generate the neighbor
 * @return the neighbor of the path
 * @timecomplexity O(1)
 * */
vector<string> Solver::getNeighbor(const vector<string>& path) {
    vector<string> newPath = path;
    int size = newPath.size();
    int i = 1 + rand() % (size - 2);
    int j = 1 + rand() % (size - 2);
    swap(newPath[i], newPath[j]);
    return newPath;
}

/**
 * @brief Method that calculates the acceptance probability
 * @param currentCost Current cost of the path
 * @param newCost New cost of the path
 * @param temperature Temperature of the system
 * @return the acceptance probability
 * @timecomplexity O(1)
 * */
double Solver::acceptanceProbability(double currentCost, double newCost, double temperature) {
    if (newCost < currentCost) {
        return 1.0;
    }
    return exp((currentCost - newCost) / temperature);
}

/**
 * @brief Method that solves the TSP problem using the simulated annealing heuristic
 * @param graph Graph that contains the vertices and edges
 * @return the path of the best solution
 * @timecomplexity O(N^2) where N is the number of vertices in the graph
 * */
pair<vector<string>, double> Solver::simulatedAnnealing(Graph<string> *graph) {
    double temperature = 10000.0;
    double coolingRate = 0.003;
    pair<vector<string>, double> result = greedyHeuristic(graph);
    vector<string> currentPath = result.first;
    double currentCost = getCost(graph, currentPath);

    vector<string> bestPath = currentPath;
    double bestCost = currentCost;

    while (temperature > 1) {
        vector<string> newPath = getNeighbor(currentPath);
        double newCost = getCost(graph, newPath);

        if (acceptanceProbability(currentCost, newCost, temperature) > ((double) rand() / (RAND_MAX))) {
            currentPath = newPath;
            currentCost = newCost;
        }

        if (currentCost < bestCost) {
            bestPath = currentPath;
            bestCost = currentCost;
        }

        temperature *= 1 - coolingRate;
    }

    return make_pair(bestPath, bestCost);
}
/**
 * @brief Method that calculates the total distance of a path
 * @param path Path to calculate the distance
 * @param graph Graph that contains the vertices and edges
 * @return the total distance of the path
 * @timecomplexity O(N) where N is the number of vertices in the graph
 * */
double Solver::calculateTotalDistance(vector<string>& path, Graph<string>* graph) {
    double totalDistance = 0.0;
    for (int i = 0; i < path.size() - 1; i++) {
        Edge<string>* edge = graph->findEdge(path[i], path[i+1]);
        if (edge != nullptr) {
            totalDistance += edge->getWeight();
        }
    }
    return totalDistance;
}
/**
 * @brief Method that finds the minimum weight perfect matching
 * @param graph Graph that contains the vertices and edges
 * @param odd_degree_vertices Vertices with odd degree
 * @return the minimum weight perfect matching
 * @timecomplexity O(N^2) where N is the number of vertices in the graph
 * */
vector<Edge<string>*> Solver::findMinWeightPMatching(Graph<string>* graph, const vector<string>& odd_degree_vertices) {
    vector<Edge<string>*> minWeightPMatching;
    int n = odd_degree_vertices.size();
    vector<bool> used(n, false);
    for(int i = 0; i < n; ++i){
        if (used[i]) {
            continue;
        }
        double minWeight = DBL_MAX;
        int minWeightIndex = -1;
        for(int j = i + 1; j < n; ++j){
            if (!used[j]) {
                double weight = graph->findEdge(odd_degree_vertices[i], odd_degree_vertices[j])->getWeight();
                if(graph->findEdge(odd_degree_vertices[i], odd_degree_vertices[j]) == nullptr){
                   return vector<Edge<string>*> {};
                }
                if (weight < minWeight) {
                    minWeight = weight;
                    minWeightIndex = j;
                }
            }
        }
        if(minWeightIndex != -1){
            minWeightPMatching.push_back(graph->findEdge(odd_degree_vertices[i], odd_degree_vertices[minWeightIndex]));
            used[i] = true;
            used[minWeightIndex] = true;
        }
    }
    return minWeightPMatching;
}
/**
 * @brief Method that finds the Eulerian tour
 * @param source Source vertex
 * @param graph Graph that contains the vertices and edges
 * @return the Eulerian tour
 * @timecomplexity O(N) where N is the number of vertices in the graph
 * */
vector<string> Solver::EulerianTour(string source, Graph<string>* graph) {
    stack<string> curr_path;
    vector<string> circuit;
    curr_path.push(source);

    string curr_v = source;
    while (!curr_path.empty()) {

        if (graph->findVertex(curr_v)->getAdj().empty()) {
            circuit.push_back(curr_v);

            curr_v = curr_path.top();
            curr_path.pop();
        }
        else {

            Vertex<string>* neighbor = graph->findVertex(curr_v)->getAdj().back()->getDest();

            graph->removeEdge(curr_v, neighbor->getInfo());

            curr_path.push(curr_v);


            curr_v = neighbor->getInfo();
        }
    }
    reverse(circuit.begin(), circuit.end());

    return circuit;
}
/**
 * @brief Method that solves the TSP problem using Cristopher's heuristic
 * @param graph Graph that contains the vertices and edges
 * @param source Source vertex
 * @timecomplexity O(N^2) where N is the number of vertices in the graph
 * */
void Solver::tsp_cristopher(Graph<string>* graph, string source) {
    vector<Edge<string>*> mst = graph->prim();

    vector<string> odd_degree_vertices;
    for (auto& vertex : graph->getVertexSet()) {
        if (vertex->getAdj().size() % 2 != 0) {
            odd_degree_vertices.push_back(vertex->getInfo());
        }
    }

    vector<Edge<string>*> min_weight_p_matching = findMinWeightPMatching(graph, odd_degree_vertices);

    Graph<string>* multigraph = new Graph<string>(*graph);
    for (auto& edge : min_weight_p_matching) {
        multigraph->addEdge(edge->getOrig()->getInfo(), edge->getDest()->getInfo(), edge->getWeight());
    }

    vector<string> eulerian_circuit = EulerianTour(source, multigraph);

    vector<string> tsp_tour;
    unordered_set<string> visited;
    for (auto& vertex : eulerian_circuit) {
        if (visited.find(vertex) == visited.end()) {
            tsp_tour.push_back(vertex);
            visited.insert(vertex);
        }
    }
    tsp_tour.push_back(source);

    double total_distance = calculateTotalDistance(tsp_tour, graph);
    if (total_distance == 0) {
        cout << "No solution found" << endl;
        return;
    }
    cout << "Path: ";
    int count = 0;
    for (auto& vertex : tsp_tour) {
        cout << vertex << " ";
        count++;
        if (count % 50 == 0) {
            cout << endl;
        }
    }

    cout << "\nTotal distance: " << total_distance << endl;

    delete multigraph;
}



