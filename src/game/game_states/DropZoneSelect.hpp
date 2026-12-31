#ifndef KILLTEAM_SRC_GAME_GAME_STATE_DropZoneSelect_H
#define KILLTEAM_SRC_GAME_GAME_STATE_DropZoneSelect_H

#include <print>

#include "Game.hpp"
#include "RandomGenerator.hpp"
#include "server_messages/drop_zone_select.pb.h"

namespace GameState
{
class DropZoneSelect {
    public:
    static GameStates::DropZoneSelect CreateStateCommand(Game::Game& game) noexcept
    {
        std::println("Create Dropzone");

        GameStates::DropZoneSelect msg{};
        const auto& [p1, p2] = game.GetPlayers();
        const auto playerSelected = Util::MakeRandomChoice(0.5, p1->GetPlayerId(), p2->GetPlayerId());
        msg.set_playeridselecting(playerSelected);

        game.SetCurrentPlayersTurn(playerSelected);

        return msg;
    }
};
}
#endif // DropZoneSelect