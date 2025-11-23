#pragma once
#include <cstdint>

namespace Offsets {
    namespace Unity {
        constexpr uint32_t GameObjectManager = 0x17FFD28; // Example offset, usually dynamic or scanned
    }

    namespace GameWorld {
        constexpr uint32_t Location = 0xB8; // String
    }

    namespace ClientLocalGameWorld {
        constexpr uint32_t BtrController = 0x20;
        constexpr uint32_t LootList = 0x178; // List<LootItem>
        constexpr uint32_t RegisteredPlayers = 0x190; // List<IPlayer>
        constexpr uint32_t MainPlayer = 0x1E0; // EFT.Player
        constexpr uint32_t SynchronizableObjectLogicProcessor = 0x218;
        constexpr uint32_t Grenades = 0x258;
    }

    namespace Player {
        constexpr uint32_t MovementContext = 0x60;
        constexpr uint32_t PlayerBody = 0x190;
        constexpr uint32_t Corpse = 0x640;
        constexpr uint32_t Location = 0x860;
        constexpr uint32_t Profile = 0x8D8;
    }

    namespace Profile {
        constexpr uint32_t Id = 0x10;
        constexpr uint32_t AccountId = 0x18;
        constexpr uint32_t Info = 0x48;
    }

    namespace PlayerInfo {
        constexpr uint32_t GroupId = 0x50;
        constexpr uint32_t Side = 0x48;
        constexpr uint32_t RegistrationDate = 0x4C;
    }

    namespace MovementContext {
        constexpr uint32_t Rotation = 0xC4; // Vector2
    }
}
