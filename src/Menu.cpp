//
// Created by aqueiros_22 on 06-05-2024.
//
#include <iostream>
#include "Menu.h"
#include "Solver.h"

using namespace std;


Menu::Menu() {}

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

void Menu::actionMenu() {
    int option;
    do {
        cout << "Choose an action:" << endl;
        cout << "1. Change Graph" << endl;
        cout << "2. Backtracking Algorithm" << endl;
        cout << "3. Triangular Approximation Heuristic" << endl;
        cout << "4. Greedy Heuristic" << endl;
        cout << "5. Simulated Annealing" << endl;
        cout << "0. Exit" << endl;
        cin >> option;

        switch (option) {
            case 1:
                this->start();
                break;
            case 2:
                clock_t start, end;
                start = clock();
                Solver().tspBacktracking(data.getGraph());
                end = clock();
                cout << "Time: " << (double)(end - start) / CLOCKS_PER_SEC << "s" << endl;
                break;
            case 3:
                clock_t start1, end1;
                start1 = clock();
                Solver().triangularApproximation(data.getGraph());
                end1 = clock();
                cout << "Time: " << (double)(end1 - start1) / CLOCKS_PER_SEC << "s" << endl;
                break;
            case 4:
                clock_t start2, end2;
                start2 = clock();
                Solver().greedyHeuristic(data.getGraph());
                end2 = clock();
                cout << "Time: " << (double)(end2 - start2) / CLOCKS_PER_SEC << "s" << endl;
                break;
            case 5:
                clock_t start3, end3;
                start3 = clock();
                Solver().greedyHeuristic(data.getGraph());
                end3 = clock();
                cout << "Time: " << (double)(end3 - start3) / CLOCKS_PER_SEC << "s" << endl;
                break;
            case 6:
                clock_t start4, end4;
                start4 = clock();
                Solver().simulatedAnnealing(data.getGraph());
                end4 = clock();
                cout << "Time: " << (double)(end4 - start4) / CLOCKS_PER_SEC << "s" << endl;
                break;
            case 0:
                cout << "Exiting..." << endl;

                break;
            default:
                cout << "Invalid option" << endl;
                break;
        }
    } while (option != 0);
}

