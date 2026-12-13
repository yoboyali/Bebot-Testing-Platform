//
// Created by Ali Hamdy on 13/12/2026.
//

#ifndef DOCKERMANAGER_H
#define DOCKERMANAGER_H


#include <iostream>
#include "curl/curl.h"
class DockerManager {



    void BuildContainer();
    void StartContainer();
    void StopContainer();
    void DeleteContainer();
    void GetStatus();

public:
    enum actions
    {
        Build,
        Start,
        Stop,
        Delete
    };
    void PerformAction(actions action);

    int RamLimit = 2;
    int CoreLimit = 2;

};



#endif //DOCKERMANAGER_H
