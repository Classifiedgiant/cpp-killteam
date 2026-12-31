#include "Game.hpp"

#include <cstdint>
#include <iostream>
#include <print>
#include <string>

#include "Player.hpp"

[[nodiscard]] bool Game::Game::IsPlayerInGame(std::uint32_t playerId) noexcept
{
    if (players_.first.has_value() && players_.first->GetPlayerId() == playerId)
        return true;

    if (players_.second.has_value() && players_.second->GetPlayerId() == playerId)
        return true;

    return false;
}

[[nodiscard]] bool Game::Game::IsFull() noexcept
{
    return players_.first.has_value() && players_.second.has_value();
}

void Game::Game::AddPlayer(std::uint32_t playerId, std::string gameConnectionToken, std::string gameId) noexcept
{
    if (IsFull())
    {
        std::println("Game is full");
        return;
    }

    if (IsPlayerInGame(playerId))
    {
        std::println("Player already in the game");
        return;
    }

    std::println("Adding player {} to game {}", playerId, gameId);
    if (players_.first.has_value())
        players_.second = Player(playerId, gameConnectionToken, gameId);
    else
        players_.first = Player(playerId, gameConnectionToken, gameId);
}

[[nodiscard]] Game::Player* Game::Game::GetPlayer(unsigned int playerId) noexcept
{

    if (players_.first && players_.first->GetPlayerId() == playerId)
        return &players_.first.value();
    else if (players_.second && players_.second->GetPlayerId() == playerId)
        return &players_.second.value();

    std::println("Player {} not found", playerId);
    return nullptr;
}

void Game::Game::SetGameId(const std::string gameId)
{
    if (!this->gameId_.empty())
    {
        std::println("Game Id is already set");
        return;
    }

    gameId_  = gameId;
}

bool Game::Game::SetCurrentPlayersTurn(uint32_t playerId)
{
    if (playerId != players_.first->GetPlayerId() || playerId != players_.second->GetPlayerId())
    {
        std::println(("PlayerId {} is not in the this game"), playerId);
        return false;
    }

    playersTurn_ = playerId;
    return true;
}

std::pair<bool, std::string> Game::Game::ConnectPlayerWebSocket(std::string_view wsToken, std::string_view playerId, drogon::WebSocketConnectionPtr conn)
{
    if (wsToken.empty() || playerId.empty()) return {false, "Player Token or playerId is empty"};

    try
    {
        const auto id = static_cast<unsigned int>(std::stoull(std::string(playerId)));
        auto player = GetPlayer(id);

        if (!player)
            return {false, "Player not in game"};

        if (player->GetConnectionToken() != wsToken)
            return {false, "Player can't access game"};

        player->SetWebsocketConnected(conn);
    }
    catch (const std::exception& ex)
    {
        std::cout << "Unable to pass playerId: " << playerId << "\n";
        return {false, "Player not in game"};
    }

    return {true, ""};
}

void Game::Game::CreateDemoGame()
{
    isDemoGame = true;
    gameId_ = "demo";
    players_ = {
        Player(1, "demo", "demo"),
        Player(2, "demo", "demo")
    };
}

void Game::Game::ResetGame() noexcept
{
    gameId_ = "";
    players_ = {};
    playersTurn_ = 0;
    isDemoGame = false;
}
