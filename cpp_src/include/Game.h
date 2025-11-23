#pragma once
#include "Memory.h"
#include "Maths.h"
#include "Offsets.h"
#include <string>
#include <vector>

class Player {
public:
    uint64_t address;
    Vector3 position;
    Vector2 rotation;
    std::string name;
    std::string groupId;
    int side;
    bool isAlive;
    bool isLocal;

    Player(uint64_t addr) : address(addr) {
        position = {0,0,0};
        rotation = {0,0};
        isAlive = true;
        side = 0;
    }

    void Update(Memory& mem) {
        if (address == 0) return;

        // 1. Read Profile Info
        uint64_t profile = mem.ReadPtr(address + Offsets::Player::Profile);
        if (profile) {
            uint64_t info = mem.ReadPtr(profile + Offsets::Profile::Info);
            // Read Nickname (simplified)
            // uint64_t nicknamePtr = mem.ReadPtr(info + 0x10);
            // name = mem.ReadWString(nicknamePtr, 32);
            name = "Player"; // Placeholder
        }

        // 2. Read Position
        // Complex chain: Player -> PlayerBody -> SkeletonRoot -> ...
        // For now, we stub it or read a direct coordinate if available (sometimes cached in MovementContext)
        uint64_t movementContext = mem.ReadPtr(address + Offsets::Player::MovementContext);
        if (movementContext) {
             // Sometimes cached here
             // position = mem.Read<Vector3>(movementContext + ...);
        }

        // Mock movement for testing UI
        static float t = 0;
        t += 0.01f;
        position.x += sin(t) * 0.1f;
    }
};

class Game {
private:
    Memory& mem;

public:
    std::vector<Player> players;
    bool inRaid = false;

    Game(Memory& memory) : mem(memory) {}

    void Update();
};
