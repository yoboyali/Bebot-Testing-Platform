//
// Created by Ali Hamdy on 13/12/2026.
//

#include "DockerManager.h"

void DockerManager::BuildContainer()
{
    std::cout<<"Building Container"<<std::endl;
}

void DockerManager::StartContainer()
{
    std::cout<<"Starting container"<<std::endl;
}

void DockerManager::StopContainer()
{
    std::cout<<"Stopping container"<<std::endl;

}

void DockerManager::DeleteContainer()
{
    std::cout<<"Deleting Container"<<std::endl;

}

void DockerManager::GetStatus()
{
}

void DockerManager::PerformAction(actions action)
{
    switch (action) {

        case Build:
            BuildContainer();
            break;
        case Start:
            StartContainer();
        case Stop:
            StopContainer();
        case Delete:
            DeleteContainer();
    }
}
