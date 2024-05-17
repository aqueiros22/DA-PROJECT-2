//
// Created by aqueiros_22 on 06-05-2024.
//

#ifndef PROJETO_DA_2_MENU_H
#define PROJETO_DA_2_MENU_H

#include "Data.h"
/**
 * @brief Class that serves as a menu for the user to interact with the program
 */
class Menu {
private:
    /*+ @brief Data object that can access all data processed*/
    Data data;
public:
    Menu();
    void start();
    void readToyGraph();
    void readExtraFullyConnectedGraph();
    void readRealWorldGraph();
    void actionMenu();
};


#endif //PROJETO_DA_2_MENU_H
