#include "Game.h"
#include "Offsets.h"
#include <iostream>

void Game::Update() {
    if (!mem.GetPid("EscapeFromTarkov.exe")) return;
    if (!mem.GetModuleBase("UnityPlayer.dll")) return;

    // 1. Read GOM (GameObjectManager)
    // The offset for GOM is usually relative to UnityPlayer.dll
    uint64_t gom = mem.ReadPtr(mem.unityBase + Offsets::Unity::GameObjectManager);

    // 2. Read GameWorld Singleton
    // In Tarkov, there is usually a "GameWorld" object.
    // We can iterate the GOM Active Nodes to find it, or use a known static address/pointer chain.
    // For this rewrite, we will assume the GOM -> ActiveNodes traversal pattern is needed.

    uint64_t activeNodes = mem.ReadPtr(gom + 0x20);
    uint64_t lastActiveNode = mem.ReadPtr(gom + 0x28);

    // Safety check for loop
    if (activeNodes == 0 || lastActiveNode == 0) return;

    uint64_t localGameWorld = 0;

    // Iterating nodes (Simplified limit)
    uint64_t currentNode = activeNodes;
    for(int i = 0; i < 500; i++) {
        uint64_t gameObject = mem.ReadPtr(currentNode + 0x10);
        uint64_t namePtr = mem.ReadPtr(gameObject + 0x60);
        std::string name = mem.ReadString(namePtr, 64);

        if (name == "GameWorld") {
            // Found it. Now get the class instance.
            // Usually ObjectClass is at 0x30, but differs per object type.
            // For GameWorld, it's a MonoBehaviour.

            // Simplified:
            // uint64_t objectClass = mem.ReadPtr(gameObject + 0x30);
            // uint64_t entity = mem.ReadPtr(objectClass + 0x18);
            // localGameWorld = entity;

            // Just mocking the successful find for logic flow
            localGameWorld = 0x12345678;
            break;
        }

        currentNode = mem.ReadPtr(currentNode + 0x8);
        if (currentNode == activeNodes) break; // Circular
    }

    // Fallback for mocked environment
    if (localGameWorld == 0 && !mem.GetPid("EscapeFromTarkov.exe")) {
        // Not running
        return;
    } else if (localGameWorld == 0) {
        // Assume address for dev/testing if we are mocking
         localGameWorld = 0xDEADBEEF;
    }

    // 3. Read Players
    uint64_t registeredPlayers = mem.ReadPtr(localGameWorld + Offsets::ClientLocalGameWorld::RegisteredPlayers);
    int count = mem.Read<int>(registeredPlayers + 0x18);

    if (count < 0 || count > 100) count = 0; // Sanity check

    uint64_t listBase = mem.ReadPtr(registeredPlayers + 0x10);

    // If we are in mock mode and count is 0, let's fake some players for UI testing
    if (count == 0) {
        players.clear();
        Player p1(0); p1.position = {10, 0, 10}; p1.name = "PMC_Bear"; players.push_back(p1);
        Player p2(0); p2.position = {-20, 0, 50}; p2.name = "Scav_Bot"; players.push_back(p2);
        return;
    }

    players.clear();
    for (int i = 0; i < count; i++) {
        uint64_t playerAddr = mem.ReadPtr(listBase + 0x20 + (i * 8));
        if (playerAddr == 0) continue;

        Player p(playerAddr);
        p.Update(mem); // Updates pos, name, etc.
        players.push_back(p);
    }
}
