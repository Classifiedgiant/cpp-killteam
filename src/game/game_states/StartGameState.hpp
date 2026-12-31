#ifndef KILLTEAM_SRC_GAME_GAME_STATE_STARTGAMESTATE_H
#define KILLTEAM_SRC_GAME_GAME_STATE_STARTGAMESTATE_H

#include <print>

#include "Game.hpp"
#include "server_messages/start_game.pb.h"

namespace GameState {
class StartGameState {

public:
  static GameStates::StartGame CreateStateCommand(Game::Game &game) noexcept {
    std::println("Creating Start Game message...");

    const auto players = game.GetPlayers();
    const auto player1Id = players.first->GetPlayerId();
    const auto player2Id = players.second->GetPlayerId();

    GameStates::StartGame msg{};

    msg.set_gametype(GameStates::GameType::GAMETYPE_FREE_FOR_ALL);

    msg.set_player1(player1Id);
    msg.set_player2(player2Id);

    *msg.mutable_player1army() = CreatePlayer1Army();
    *msg.mutable_player2army() = CreatePlayer2Army();

    *msg.mutable_level() = CreateLevel();

    return msg;
  }

private:
  static GameStates::Army CreatePlayer1Army() {
    GameStates::Army army{};
    army.set_name("Imperial");

    // all of these values are made up for the time being for testing
    auto op = army.add_operative();
    op->set_movememnt(4);
    op->set_actionpointlimit(3);
    op->set_groupactivation(1);
    op->set_defense(4);
    op->set_save(3);
    op->set_wounds(2);
    auto keyword = op->add_keywords();
    *keyword = "Imperial";

    op->mutable_model()->set_modelpath("imperial_guard.glb");
    return army;
  }

  static GameStates::Army CreatePlayer2Army() {
    GameStates::Army army{};
    army.set_name("Orks");

    // all of these values are made up for the time being for testing
    auto op = army.add_operative();
    op->set_movememnt(4);
    op->set_actionpointlimit(3);
    op->set_groupactivation(1);
    op->set_defense(5);
    op->set_save(3);
    op->set_wounds(4);
    auto keyword = op->add_keywords();
    *keyword = "Orks";

    op->mutable_model()->set_modelpath("ork.glb");
    return army;
  }

  static GameStates::Level CreateLevel() {
    GameStates::Level level{};
    level.mutable_model()->set_modelpath("favela.glb");
    return level;
  }
};
} // namespace GameState
#endif