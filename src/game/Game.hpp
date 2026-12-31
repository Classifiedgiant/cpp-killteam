#ifndef KILLTEAM_SRC_GAME_H
#define KILLTEAM_SRC_GAME_H

#include <cstdint>
#include <optional>
#include <print>
#include <string>
#include <string_view>
#include <utility>

#include <json/json.h>

#include "Player.hpp"

// needed for HasCreateStateCommand state
#include "game_states/StateConcepts.hpp"
#include "server_message.pb.h"
#include "server_messages/start_game.pb.h"

using Players = std::pair<std::optional<Game::Player>, std::optional<Game::Player>>;

namespace Game
{
class Game
{
private:
std::string gameId_ = {};
Players players_ = {};
uint32_t playersTurn_ = {};
bool isDemoGame = false;

public:
[[nodiscard]] bool IsPlayerInGame(uint32_t playerId) noexcept;
[[nodiscard]] bool IsFull() noexcept;

void AddPlayer(std::uint32_t playerId, std::string gameConnectionToken, std::string gameId) noexcept;

[[nodiscard]] Players& GetPlayers() { return players_; }
[[nodiscard]] Player* GetPlayer(unsigned int playerId) noexcept;

std::string GetGameId() const noexcept { return gameId_; };
void SetGameId(const std::string gameId);
bool SetCurrentPlayersTurn(const uint32_t playerId);

std::pair<bool, std::string> ConnectPlayerWebSocket(std::string_view wsToken, std::string_view playerId, drogon::WebSocketConnectionPtr conn);

void CreateDemoGame();
[[nodiscard]] constexpr bool IsDemoGame() const { return isDemoGame; }

void ResetGame() noexcept;

template<typename T, typename... Args>
requires HasCreateStateCommand<T, Args...>
void NotifyPlayersOfStateChange(Args&&... args);

private:
static void SetServerMessagePayload(GameStates::ServerMessage& envelope, const GameStates::StartGame& msg) {
    *envelope.mutable_startgame() = msg;
}

static void SetServerMessagePayload(GameStates::ServerMessage& envelope, const GameStates::WaitingForPlayer& msg) {
    *envelope.mutable_waitingforplayer() = msg;
}

static void SetServerMessagePayload(GameStates::ServerMessage& envelope, const GameStates::DropZoneSelect& msg) {
    *envelope.mutable_dropzoneselect() = msg;
}

bool IsBothPlayerWebSocketConnected() const { return players_.first->IsWebSocketConnected() && players_.second->IsWebSocketConnected(); };
}; // Game class

template<typename T, typename... Args>
requires HasCreateStateCommand<T, Args...>
void Game::NotifyPlayersOfStateChange(Args&&... args)
{

    std::println("Notifying players...");
    auto stateMessage = T::CreateStateCommand(std::forward<Args>(args)...);

    GameStates::ServerMessage envelope{};
    SetServerMessagePayload(envelope, stateMessage);

    std::string serializeStr{};
    envelope.SerializeToString(&serializeStr);

    if (players_.first.has_value())
    {
        std::println("Sending Player one data");
        players_.first->SendMsg(serializeStr);
    }

    if (players_.second.has_value() && !IsDemoGame())
    {
        std::println("Sending Player two data");
        players_.second->SendMsg(serializeStr);
    }
}

}


#endif