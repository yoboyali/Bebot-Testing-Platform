//
// Created by Ali Hamdy on 14/12/2026.
//

#ifndef ENV_H
#define ENV_H

#endif //ENV_H
#pragma once

struct EnvSettings {
    float background[3] = { 0.0f, 0.1f, 0.21f };
    float rotation[3]   = { 0.0f, 0.0f, 0.0f };
    float objectSize = 2.0f;
    float bebotSize  = 10.0f;
    bool  spawnRequested = false;
};