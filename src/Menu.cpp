//
// Created by aqueiros_22 on 06-05-2024.
//
#include <iostream>
#include <iomanip>
#include "Menu.h"
#include "Solver.h"

using namespace std;

/**
 * @brief Constructor of the Menu class
 */
Menu::Menu() {}

/**
 * @brief Method that starts the menu with the options for selection the graph to read
 * @timecomplexity O(1)
 * */
void Menu::start() {
    data.clearGraph();
    int option;
    cout << "Choose the type of graph to read:" << endl;
    cout << "1. Toy Graphs" << endl;
    cout << "2. Extra Fully Connected Graphs" << endl;
    cout << "3. Real-world Graphs" << endl;
    cout << "Enter your choice: ";
    cin >> option;

    switch (option) {
        case 1:
            readToyGraph();
            break;
        case 2:
            readExtraFullyConnectedGraph();
            break;
        case 3:
            readRealWorldGraph();
            break;
        default:
            cout << "Invalid option" << endl;
            break;
    }
}
/**
 * @brief Method that reads the toy graphs
 * @timecomplexity O(1)
 * */
void Menu::readToyGraph() {
    int option;
    cout << "Choose which toy graph to read:" << endl;
    cout << "1. Shipping" << endl;
    cout << "2. Stadiums" << endl;
    cout << "3. Tourism" << endl;
    cout << "Enter your choice: ";
    cin >> option;

    data.readToyGraphs(option);
    actionMenu();
}
/**
 * @brief Method that reads the extra fully connected graphs
 * @timecomplexity O(1)
 * */
void Menu::readExtraFullyConnectedGraph() {
    int option;
    cout << "Choose which extra fully connected graph to read:" << endl;
    cout << "1. 25 Edges" << endl;
    cout << "2. 50 Edges" << endl;
    cout << "3. 75 Edges" << endl;
    cout << "4. 100 Edges" << endl;
    cout << "5. 200 Edges" << endl;
    cout << "6. 300 Edges" << endl;
    cout << "7. 400 Edges" << endl;
    cout << "8. 500 Edges" << endl;
    cout << "9. 600 Edges" << endl;
    cout << "10. 700 Edges" << endl;
    cout << "11. 800 Edges" << endl;
    cout << "12. 900 Edges" << endl;
    cout << "Enter your choice: ";
    cin >> option;

    data.readExtra(option);
    actionMenu();
}
/**
 * @brief Method that reads the real-world graphs
 * @timecomplexity O(1)
 * */
void Menu::readRealWorldGraph() {
    int option;
    cout << "Choose which real-world graph to read:" << endl;
    cout << "1. Graph 1" << endl;
    cout << "2. Graph 2" << endl;
    cout << "3. Graph 3" << endl;
    cout << "Enter your choice: ";
    cin >> option;

    data.readReal(option);
    actionMenu();
}
/**
 * @brief Method that shows the menu with the options for the user to interact with the program
 * @timecomplexity O(1)
 * */
void Menu::actionMenu() {
    int option;
    clock_t start, end;
    pair<vector<string>, double> result;
    string startVertex;
    int count = 0;

    do {
        cout << "Choose an action:" << endl;
        cout << "1. Change Graph" << endl;
        cout << "2. Backtracking Algorithm" << endl;
        cout << "3. Triangular Approximation Heuristic" << endl;
        cout << "4. Greedy Heuristic" << endl;
        cout << "5. Simulated Annealing" << endl;
        cout << "6. Real Word" << endl;
        cout << "0. Exit" << endl;
        cin >> option;

        switch (option) {
            case 1:
                this->start();
                break;
            case 2:
                start = clock();
                Solver().tspBacktracking(data.getGraph());
                end = clock();
                cout << "Time: " << (double)(end - start) / CLOCKS_PER_SEC << "s" << endl;
                break;
            case 3:
                start = clock();
                Solver().triangularApproximation(data.getGraph());
                end = clock();
                cout << "Time: " << (double)(end - start) / CLOCKS_PER_SEC << "s" << endl;
                break;
            case 4:
                start = clock();
                result = Solver().greedyHeuristic(data.getGraph());
                end = clock();
                cout << "Time: " << (double)(end - start) / CLOCKS_PER_SEC << "s" << endl;
                cout << "Path: ";
                for(const auto& vertex : result.first) {
                    cout << vertex << " ";
                    count++;
                    if(count % 50 == 0) {
                        cout << endl;
                    }
                }

                cout << endl;
                cout << "Cost: " << fixed << setprecision(2) << result.second << endl;

                break;
            case 5:
                start = clock();
                result = Solver().simulatedAnnealing(data.getGraph());
                end = clock();
                cout << "Time: " << (double)(end - start) / CLOCKS_PER_SEC << "s" << endl;
                cout << "Path: ";
                for(const auto& vertex : result.first) {
                    cout << vertex << " ";
                    count++;
                    if(count % 50 == 0) {
                        cout << endl;
                    }
                }
                cout << "Cost: " << fixed << setprecision(2) << result.second << endl;
                break;
            case 6:
                cout << "Enter the start vertex for the real-world TSP: ";
                cin >> startVertex;


                if (data.getGraph()->findVertex(startVertex) == nullptr) {
                    cout << "The entered vertex does not exist in the graph." << endl;
                    return;
                }
                start = clock();
                Solver().tsp_cristopher(data.getGraph(), startVertex);
                end = clock();
                cout << "Time: " << (double)(end - start) / CLOCKS_PER_SEC << "s" << endl;
                break;
        }
    } while (option != 0);
}

