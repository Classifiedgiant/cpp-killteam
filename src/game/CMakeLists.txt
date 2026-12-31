project(GameLib LANGUAGES CXX)

find_package(jsoncpp CONFIG REQUIRED)
find_package(Protobuf CONFIG REQUIRED)

add_library(${PROJECT_NAME}
    Game.cpp
    Player.cpp

    # Proto files
    # server messages
    ${CMAKE_CURRENT_SOURCE_DIR}/proto/server_messages/start_game.proto
    ${CMAKE_CURRENT_SOURCE_DIR}/proto/server_messages/waiting_for_player.proto
    ${CMAKE_CURRENT_SOURCE_DIR}/proto/server_messages/drop_zone_select.proto

    # client messages
    ${CMAKE_CURRENT_SOURCE_DIR}/proto/client_messages/drop_zone_selected.proto

    ${CMAKE_CURRENT_SOURCE_DIR}/proto/server_message.proto
    ${CMAKE_CURRENT_SOURCE_DIR}/proto/client_message.proto)

target_include_directories(${PROJECT_NAME}
PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    game_states

    # protobuf files
    ${CMAKE_CURRENT_BINARY_DIR})

target_link_libraries(${PROJECT_NAME}
PUBLIC
    JsonCpp::JsonCpp
    protobuf::libprotobuf)

protobuf_generate(TARGET ${PROJECT_NAME} IMPORT_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/proto)