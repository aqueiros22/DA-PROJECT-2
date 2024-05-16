//
// Created by miguel on 08-05-2024.
//

#include <cstdint>
#include "Solver.h"
#include <cmath>
#include <unordered_map>

#define R 6371.0

using namespace std;

Solver::Solver() {
    this->bestCost = INT32_MAX;
}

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



double haversine(double lat1, double lon1, double lat2, double lon2) {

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
double Solver::triangularApproximation(Graph<string>* graph) {
    double totalDistance = 0.0;
    vector<Edge<string>*> minimumSpanningTree = graph->prim();

    unordered_map<string, bool> vertexVisitedStatus;
    vector<string> traversalOrder;
    triangularDfs(minimumSpanningTree, minimumSpanningTree[0]->getOrig(), vertexVisitedStatus, traversalOrder);

    cout << "Path: ";
    for(const auto& vertex : traversalOrder) {
        cout << vertex << " ";
    }
    cout << "0" << endl;

    totalDistance = getDistance(graph, traversalOrder);
    cout << "Total Distance: " << totalDistance << endl;

    return totalDistance;
}

void Solver::triangularDfs(vector<Edge<string>*>& minimumSpanningTree, Vertex<string>* currentVertex, unordered_map<string, bool>& vertexVisitedStatus, vector<string>& traversalSequence) {
    vertexVisitedStatus[currentVertex->getInfo()] = true;
    traversalSequence.push_back(currentVertex->getInfo());
    for(auto edge: minimumSpanningTree){
        if(edge->getOrig()->getInfo() == currentVertex->getInfo() && !vertexVisitedStatus[edge->getDest()->getInfo()]){
            triangularDfs(minimumSpanningTree, edge->getDest(), vertexVisitedStatus, traversalSequence);
        }
    }
}
vector<string> Solver::greedyHeuristic(Graph<string>* graph) {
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

    cout << "Path: ";
    for(const auto& vertex : path) {
        cout << vertex << " ";
    }
    cout << endl;

    cout << "Total Distance: " << totalDistance << endl;

    return path;
}
double Solver::getCost(Graph<string>* graph, const vector<string>& path) {

    return getDistance(graph, path);
}

vector<string> Solver::getNeighbor(const vector<string>& path) {
    vector<string> newPath = path;
    int size = newPath.size();
    int i = 1 + rand() % (size - 2);
    int j = 1 + rand() % (size - 2);
    swap(newPath[i], newPath[j]);
    return newPath;
}


double Solver::acceptanceProbability(double currentCost, double newCost, double temperature) {
    if (newCost < currentCost) {
        return 1.0;
    }
    return exp((currentCost - newCost) / temperature);
}


vector<string> Solver::simulatedAnnealing(Graph<string>* graph) {
    double temperature = 10000.0;
    double coolingRate = 0.003;

    vector<string> currentPath = greedyHeuristic(graph);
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

    cout << "Best Path: ";
    for(const auto& vertex : bestPath) {
        cout << vertex << " ";
    }
    cout << endl;

    cout << "Best Cost: " << bestCost << endl;

    return bestPath;
}
