#include "tumbleweed.h"
#include "base_env.h"
#include "color_message.h"
#include "random.h"
#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

using namespace minizero::utils;

namespace minizero::env::tumbleweed {

namespace {

    // clang-format off
    const char *const field_names[kHexFields] = {
                       "A1", "B1", "C1", "D1", "E1", "F1",
                    "A2", "B2", "C2", "D2", "E2", "F2", "G2",
                 "A3", "B3", "C3", "D3", "E3", "F3", "G3", "H3",
              "A4", "B4", "C4", "D4", "E4", "F4", "G4", "H4", "I4",
           "A5", "B5", "C5", "D5", "E5", "F5", "G5", "H5", "I5", "J5",
        "A6", "B6", "C6", "D6", "E6", "F6", "G6", "H6", "I6", "J6", "K6",
           "B7", "C7", "D7", "E7", "F7", "G7", "H7", "I7", "J7", "K7",
              "C8", "D8", "E8", "F8", "G8", "H8", "I8", "J8", "K8",
                 "D9", "E9", "F9", "G9", "H9", "I9", "J9", "K9",
                    "E10","F10","G10","H10","I10","J10","K10",  // NOLINT
                       "F11","G11","H11","I11","J11","K11",  // NOLINT
    };

    const int8_t neighbors[6][kHexFields] = {
        {  1,  2,  3,  4,  5, -1,  7,  8,  9, 10, 11, 12, -1, 14, 15, 16, 17, 18, 19, 20, -1, 22, 23, 24, 25, 26, 27, 28, 29, -1, 31, 32, 33, 34, 35, 36, 37, 38, 39, -1, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, -1, 52, 53, 54, 55, 56, 57, 58, 59, 60, -1, 62, 63, 64, 65, 66, 67, 68, 69, -1, 71, 72, 73, 74, 75, 76, 77, -1, 79, 80, 81, 82, 83, 84, -1, 86, 87, 88, 89, 90, -1 },
        {  7,  8,  9, 10, 11, 12, 14, 15, 16, 17, 18, 19, 20, 22, 23, 24, 25, 26, 27, 28, 29, 31, 32, 33, 34, 35, 36, 37, 38, 39, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, -1, 61, 62, 63, 64, 65, 66, 67, 68, 69, -1, 70, 71, 72, 73, 74, 75, 76, 77, -1, 78, 79, 80, 81, 82, 83, 84, -1, 85, 86, 87, 88, 89, 90, -1, -1, -1, -1, -1, -1, -1 },
        {  6,  7,  8,  9, 10, 11, 13, 14, 15, 16, 17, 18, 19, 21, 22, 23, 24, 25, 26, 27, 28, 30, 31, 32, 33, 34, 35, 36, 37, 38, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, -1, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, -1, 61, 62, 63, 64, 65, 66, 67, 68, 69, -1, 70, 71, 72, 73, 74, 75, 76, 77, -1, 78, 79, 80, 81, 82, 83, 84, -1, 85, 86, 87, 88, 89, 90, -1, -1, -1, -1, -1, -1 },
        { -1,  0,  1,  2,  3,  4, -1,  6,  7,  8,  9, 10, 11, -1, 13, 14, 15, 16, 17, 18, 19, -1, 21, 22, 23, 24, 25, 26, 27, 28, -1, 30, 31, 32, 33, 34, 35, 36, 37, 38, -1, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, -1, 51, 52, 53, 54, 55, 56, 57, 58, 59, -1, 61, 62, 63, 64, 65, 66, 67, 68, -1, 70, 71, 72, 73, 74, 75, 76, -1, 78, 79, 80, 81, 82, 83, -1, 85, 86, 87, 88, 89 },
        { -1, -1, -1, -1, -1, -1, -1,  0,  1,  2,  3,  4,  5, -1,  6,  7,  8,  9, 10, 11, 12, -1, 13, 14, 15, 16, 17, 18, 19, 20, -1, 21, 22, 23, 24, 25, 26, 27, 28, 29, -1, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 51, 52, 53, 54, 55, 56, 57, 58, 59, 61, 62, 63, 64, 65, 66, 67, 68, 70, 71, 72, 73, 74, 75, 76, 78, 79, 80, 81, 82, 83 },
        { -1, -1, -1, -1, -1, -1,  0,  1,  2,  3,  4,  5, -1,  6,  7,  8,  9, 10, 11, 12, -1, 13, 14, 15, 16, 17, 18, 19, 20, -1, 21, 22, 23, 24, 25, 26, 27, 28, 29, -1, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, -1, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 52, 53, 54, 55, 56, 57, 58, 59, 60, 62, 63, 64, 65, 66, 67, 68, 69, 71, 72, 73, 74, 75, 76, 77, 79, 80, 81, 82, 83, 84 },
    };

    // Maps from the 11x11 = 121 square board to the 91-field hexagonal board
    const int8_t square_to_hex[kSquareFields] = {
         0,  1,  2,  3,  4,  5, -1, -1, -1, -1, -1,
         6,  7,  8,  9, 10, 11, 12, -1, -1, -1, -1,
        13, 14, 15, 16, 17, 18, 19, 20, -1, -1, -1,
        21, 22, 23, 24, 25, 26, 27, 28, 29, -1, -1,
        30, 31, 32, 33, 34, 35, 36, 37, 38, 39, -1,
        40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50,
        -1, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60,
        -1, -1, 61, 62, 63, 64, 65, 66, 67, 68, 69,
        -1, -1, -1, 70, 71, 72, 73, 74, 75, 76, 77,
        -1, -1, -1, -1, 78, 79, 80, 81, 82, 83, 84,
        -1, -1, -1, -1, -1, 85, 86, 87, 88, 89, 90,
     };

    // Maps from the 91-field hexagonal board to the 11x11 = 121 square board
    const int8_t hex_to_square[kHexFields] = {
                          0,    1,    2,    3,    4,    5,
                      11,   12,   13,   14,   15,   16,   17,
                   22,   23,   24,   25,   26,   27,   28,   29,
                33,   34,   35,   36,   37,   38,   39,   40,   41,
             44,   45,   46,   47,   48,   49,   50,   51,   52,   53,
          55,   56,   57,   58,   59,   60,   61,   62,   63,   64,   65,
             67,   68,   69,   70,   71,   72,   73,   74,   75,   76,
                79,   80,   81,   82,   83,   84,   85,   86,   87,
                   91,   92,   93,   94,   95,   96,   97,   98,
                      103,  104,  105,  106,  107,  108,  109,
                         115,  116,  117,  118,  119,  120,
    };

    const int8_t edge_distance[kSquareFields] = {
         1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0,
         1, 2, 2, 2, 2, 2, 1, 0, 0, 0, 0,
         1, 2, 3, 3, 3, 3, 2, 1, 0, 0, 0,
         1, 2, 3, 4, 4, 4, 3, 2, 1, 0, 0,
         1, 2, 3, 4, 5, 5, 4, 3, 2, 1, 0,
         1, 2, 3, 4, 5, 6, 5, 4, 3, 2, 1,
         0, 1, 2, 3, 4, 5, 5, 4, 3, 2, 1,
         0, 0, 1, 2, 3, 4, 4, 4, 3, 2, 1,
         0, 0, 0, 1, 2, 3, 3, 3, 3, 2, 1,
         0, 0, 0, 0, 1, 2, 2, 2, 2, 2, 1,
         0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1,
    };
    // clang-format on

    int fieldByName(std::string_view sv)
    {
        for (size_t i = 0; i < std::size(field_names); ++i) {
            if (sv == field_names[i]) return i;
        }
        return -1;
    }

    // Random position generation logic from Caia
    std::pair<int, int> generateRandomStack()
    {
        const int ORDER = kBoardSize;
        const int SIZE = (2 * ORDER - 1);
        int row, col;
        for (;;) {
            row = 1 + Random::randInt() % (SIZE - 2);
            col = 1 + Random::randInt() % (SIZE - 2);
            if (abs(row - col) >= ORDER - 1) continue;
            if (row == ORDER - 1 && col == ORDER - 1) continue;
            break;
        }
        return {row, col};
    }

    std::string encodeRowCol(int row, int col)
    {
        std::ostringstream oss;
        oss << static_cast<char>('A' + col) << (1 + row);
        return oss.str();
    }

    std::pair<std::string, std::string> generateRandomStackStrings()
    {
        int redRow, redCol, whiteRow, whiteCol;
        for (;;) {
            std::tie(redRow, redCol) = generateRandomStack();
            std::tie(whiteRow, whiteCol) = generateRandomStack();
            if (redRow == whiteRow && redCol == whiteCol) continue;
            if (abs(redRow - whiteRow) > 1) break;
            if (abs(redCol - whiteCol) > 1) break;
            if (redRow + redCol == whiteRow + whiteCol) break;
        }
        return {
            encodeRowCol(redRow, redCol),
            encodeRowCol(whiteRow, whiteCol),
        };
    }

    std::pair<int, int> generateRandomStacks()
    {
        auto [s, t] = generateRandomStackStrings();
        int i = fieldByName(s);
        int j = fieldByName(t);
        assert(i >= 0 && j >= 0);
        return {i, j};
    }

    constexpr int playerIndex(Player player)
    {
        switch (player) {
            case Player::kPlayer1: return 0;
            case Player::kPlayer2: return 1;
            default: return -1;
        }
    }

    constexpr Player playerByIndex(int i)
    {
        switch (i) {
            case 0: return Player::kPlayer1;
            case 1: return Player::kPlayer2;
            default: return Player::kPlayerNone;
        }
    }

    // Like getNextPlayer(player, 2) but more efficient
    constexpr Player other(Player player)
    {
        return static_cast<Player>(static_cast<int>(player) ^ 3);
    }

    static_assert(other(Player::kPlayer1) == Player::kPlayer2);
    static_assert(other(Player::kPlayer2) == Player::kPlayer1);

    void recalculateLinesOfSight(std::vector<Cell>& board, int field, Player new_player, Player old_player)
    {
        assert(new_player == Player::kPlayer1 || new_player == Player::kPlayer2);
        static_assert(static_cast<int>(Player::kPlayerNone) == 0);
        static_assert(static_cast<int>(Player::kPlayer1) == 1);
        static_assert(static_cast<int>(Player::kPlayer2) == 2);

        if (old_player == new_player) {
            // Upgrade own tower. This doesn't change any lines of sight!
            return;
        }

        const int p = playerIndex(new_player);
        const int o = 1 - p;
        if (old_player == other(new_player)) {
            // Replace opponent's tower with our own.
            int8_t los[3] = {};
            for (int d = 0; d < 6; ++d) {
                for (int g = neighbors[d][field]; g != -1; g = neighbors[d][g]) {
                    --board[g].los[o];
                    ++board[g].los[p];
                    if (board[g].height > 0) {
                        ++los[static_cast<int>(board[g].player)];
                        break;
                    }
                }
            }
            board[field].los[0] = los[1];
            board[field].los[1] = los[2];
            return;
        }

        if (field == kHexFields / 2) {
            // Replace neutral tower in the center.
            int8_t los[3] = {};
            for (int d = 0; d < 6; ++d) {
                for (int g = neighbors[d][field]; g != -1; g = neighbors[d][g]) {
                    ++board[g].los[p];
                    if (board[g].height > 0) {
                        ++los[static_cast<int>(board[g].player)];
                        break;
                    }
                }
            }
            board[field].los[0] = los[1];
            board[field].los[1] = los[2];
            return;
        }

        // New tower. First determine which colors lie in every direction, so we can
        // decide which lines of sight we need to increase/decrease.
        int8_t los[3] = {};
        Player color[6];
        for (int d = 0; d < 6; ++d) {
            for (int g = neighbors[d][field];; g = neighbors[d][g]) {
                if (g == -1) {
                    color[d] = Player::kPlayerNone;
                    break;
                }
                if (board[g].height > 0) {
                    Player c = board[g].player;
                    color[d] = c;
                    ++los[static_cast<int>(color[d])];
                    break;
                }
            }
        }
        board[field].los[0] = los[1];
        board[field].los[1] = los[2];

        for (int d = 0; d < 6; ++d) {
            Player opposite_color = color[(d + 3) % 6];
            if (opposite_color == new_player) continue;

            if (opposite_color == Player::kPlayerNone) {
                for (int g = neighbors[d][field]; g != -1; g = neighbors[d][g]) {
                    ++board[g].los[p];
                    if (board[g].height > 0) break;
                }
            } else {
                assert(opposite_color == other(new_player));
                for (int g = neighbors[d][field]; g != -1; g = neighbors[d][g]) {
                    --board[g].los[o];
                    ++board[g].los[p];
                    if (board[g].height > 0) break;
                }
            }
        }
    }

    void playAllMoves(std::vector<Cell>& board, Player player)
    {
        int p = playerIndex(player);
        for (;;) {
            bool changed = false;
            for (int field = 0; field < static_cast<int>(board.size()); ++field) {
                Cell& cell = board[field];
                if (cell.los[p] > cell.height && cell.los[p] >= cell.los[1 - p]) {
                    Player old_player = cell.player;
                    cell.height = cell.los[p];
                    cell.player = player;
                    // TODO: it might be more efficient to recalculate lines of
                    // sight globally after one pass through the board?
                    recalculateLinesOfSight(board, field, player, old_player);
                    changed = true;
                }
            }
            if (!changed) break;
        }
    }

    // Calculates whether the given player has any move other than a reinforcing
    // move: i.e. a move on an empty space or capturing a tower.
    bool hasActiveMove(const std::vector<Cell>& board, Player player)
    {
        int p = playerIndex(player);
        for (const Cell& cell : board) {
            if (cell.player != player &&
                cell.los[p] > cell.height &&
                cell.los[p] >= cell.los[1 - p]) {
                return true;
            }
        }
        return false;
    }

    std::vector<Player> calculateTerritory(const std::vector<Cell>& board)
    {
        std::vector<Cell> copy1 = board;
        std::vector<Cell> copy2 = board;
        playAllMoves(copy1, Player::kPlayer2);
        playAllMoves(copy1, Player::kPlayer1);
        playAllMoves(copy2, Player::kPlayer1);
        playAllMoves(copy2, Player::kPlayer2);

        std::vector<Player> territory(board.size(), Player::kPlayerNone);
        for (int i = 0; i < static_cast<int>(board.size()); ++i) {
            if (copy1[i].player == Player::kPlayer1) {
                territory[i] = Player::kPlayer1;
            } else if (copy2[i].player == Player::kPlayer2) {
                territory[i] = Player::kPlayer2;
            } else {
                // Unsettled territory already initialized to kPlayerNone
            }
        }
        return territory;
    }

    Player calculateWinner(const std::vector<Cell>& board)
    {
        int score = 0;
        for (Player player : calculateTerritory(board)) {
            if (player == Player::kPlayer1) {
                ++score;
            } else if (player == Player::kPlayer2) {
                --score;
            } else {
                // Unsettled territory remains. This can happen when the final
                // territories depend on which towers the player reinforces.
                return Player::kPlayerNone;
            }
        }
        if (score > 0) return Player::kPlayer1;
        if (score < 0) return Player::kPlayer2;
        // Since the field size is odd and at this point we know there is no neutral
        // territory, the score cannot be 0.
        assert(score != 0);
        return Player::kPlayerNone;
    }

} // namespace

TumbleweedAction::TumbleweedAction(const std::vector<std::string>& action_string_args, int board_size)
{
    assert(action_string_args.size() == 2);
    assert(action_string_args[0].size() == 1);
    player_ = charToPlayer(action_string_args[0][0]);
    assert(player_ == Player::kPlayer1 || player_ == Player::kPlayer2);

    int i = fieldByName(action_string_args[1]);
    assert(i != -1);
    action_id_ = i;
}

std::string TumbleweedAction::toConsoleString() const
{
    size_t i = getActionID();
    assert(i < std::size(field_names));
    return field_names[i];
}

TumbleweedEnv::TumbleweedEnv()
{
    reset();
}

void TumbleweedEnv::setUp()
{
    // int i = 0, j = 33;  // A1, D5 (a balanced opening position)
    auto [i, j] = generateRandomStacks();
    bool ok1 = act(TumbleweedAction(i, Player::kPlayer1));
    bool ok2 = act(TumbleweedAction(j, Player::kPlayer2));
    assert(ok1 && ok2);
}

void TumbleweedEnv::reset()
{
    winner_ = Player::kPlayerNone;
    turn_ = Player::kPlayer1;
    actions_.clear();
    board_.assign(kHexFields, Cell{.player = Player::kPlayerNone, .height = 0});
    board_[kHexFields / 2].height = 2; // neutral stack
    // territory = {0, 0};
}

bool TumbleweedEnv::act(const TumbleweedAction& action)
{
    if (!isLegalAction(action)) return false;

    int field = action.getActionID();
    Cell& cell = board_[field];
    Player old_player = cell.player;
    Player new_player = action.getPlayer();
    if (actions_.size() < kNumSetupActions) {
        // Setup move
        cell.height = 1;
        cell.player = new_player;
    } else {
        // Regular move.
        cell.height = cell.getLoS(action.getPlayer());
        cell.player = new_player;
    }
    actions_.push_back(action);
    turn_ = action.nextPlayer();
    recalculateLinesOfSight(board_, field, new_player, old_player);

    // Calculating territories is expensive. As an optimization, we only update
    // the winner if the next player has no active moves (i.e. no moves except
    // those that reinforce his own towers). This leads to slightly longer games
    // but doesn't change the ultimate outcome.
    if (actions_.size() >= kNumSetupActions && !hasActiveMove(board_, turn_)) {
        winner_ = calculateWinner(board_);
    }
    return true;
}

bool TumbleweedEnv::act(const std::vector<std::string>& action_string_args)
{
    return act(TumbleweedAction(action_string_args));
}

std::vector<TumbleweedAction> TumbleweedEnv::getLegalActions() const
{
    std::vector<TumbleweedAction> actions;
    for (int pos = 0; pos < kHexFields; ++pos) {
        TumbleweedAction action(pos, turn_);
        if (!isLegalAction(action)) continue;
        actions.push_back(action);
    }
    return actions;
}

bool TumbleweedEnv::isLegalAction(const TumbleweedAction& action) const
{
    if (isTerminal()) return false;

    if (action.getPlayer() != turn_) return false; // wrong player

    int field = action.getActionID();
    if (static_cast<size_t>(field) >= board_.size()) return false; // invalid field index
    const Cell& cell = board_[field];

    if (actions_.size() < kNumSetupActions) {
        // Setup move
        if (cell.height != 0) return false; // field not empty
    } else {
        // Regular move.
        int p = playerIndex(turn_);
        if (cell.los[p] <= cell.height) return false;    // LoS too low
        if (cell.los[p] < cell.los[1 - p]) return false; // suicide move
    }
    return true;
}

float TumbleweedEnv::getEvalScore(bool is_resign /* = false */) const
{
    if (is_resign) {
        return turn_ == Player::kPlayer1 ? -1. : 1.;
    }
    switch (winner_) {
        case Player::kPlayer1: return 1.0f;
        case Player::kPlayer2: return -1.0f;
        default: return 0.0f;
    }
}

std::vector<float> TumbleweedEnv::getFeatures(utils::Rotation rotation /* = utils::Rotation::kRotationNone */) const
{
    std::vector<float> features(kNumInputChannels * kSquareFields, 0.0f);
    float* channel = features.data();

    float scale = 1.0 / kBoardSize;

    // Channel 0: current player
    // (MAYBE: switch to one-hot encoding?)
    for (int pos = 0; pos < kSquareFields; ++pos) {
        channel[pos] = turn_ == Player::kPlayer1 ? 0.0f : 1.0f;
    }
    channel += kSquareFields;

    // Channel 1: distance to edge
    // (MAYBE: switch to one-hot encoding?)
    for (int pos = 0; pos < kSquareFields; ++pos) {
        channel[pos] = edge_distance[pos] * scale;
    }
    channel += kSquareFields;

    // Channel 2, 3, 4: stack height per player
    // (MAYBE: one hot encoding instead?)
    // (MAYBE: encode neutral differently? it's extremely sparse now)
    for (Player player : {Player::kPlayer1, Player::kPlayer2, Player::kPlayerNone}) {
        for (int pos = 0; pos < kHexFields; ++pos) {
            if (board_[pos].height > 0 && board_[pos].player == player) {
                channel[hex_to_square[pos]] = board_[pos].height * scale;
            }
        }
        channel += kSquareFields;
    }

    // Channel 5, 6: lines of sight
    // (Maybe: one hot encoding instead?)
    for (int p = 0; p < 2; ++p) {
        for (int pos = 0; pos < kHexFields; ++pos) {
            channel[hex_to_square[pos]] = board_[pos].los[p] * scale;
        }
        channel += kSquareFields;
    }

    assert(channel == features.data() + features.size());
    return features;
}

// Not sure what this does -- apparently only used by MuZero?
// For now, I just output the 1 hot encoded vector corresponding to the given
// action which is what the Tic-Tac-Toe and Hex implementations do.
std::vector<float> TumbleweedEnv::getActionFeatures(const TumbleweedAction& action, utils::Rotation rotation /* = utils::Rotation::kRotationNone */) const
{
    std::vector<float> action_features(kSquareFields, 0.0f);
    action_features[hex_to_square[action.getActionID()]] = 1.0f;
    return action_features;
}

std::string TumbleweedEnv::toString() const
{
    auto p1_fg = minizero::utils::TextColor::kWhite;
    auto p1_bg = minizero::utils::TextColor::kRed;
    auto p2_fg = minizero::utils::TextColor::kBlack;
    auto p2_bg = minizero::utils::TextColor::kWhite;

    std::string res;
    for (int i = 0; i < kBoardSize; ++i) {
        res += "  ";
    }
    res += "     ";
    for (int i = 0; i < kBoardSize; ++i) {
        res += "   ";
        res += static_cast<char>('A' + i);
    }
    res += '\n';
    for (int i = 0; i < kBoardSize; ++i) {
        res += "  ";
    }
    res += "    ";
    for (int i = 0; i < kBoardSize; ++i) {
        res += "   /";
    }
    res += '\n';

    int field = 0;
    for (int row = 0; row < 2 * kBoardSize - 1; ++row) {
        int fields_in_row = std::min(kBoardSize + row, 3 * kBoardSize - 2 - row);
        for (int i = 0; i < 2 * kBoardSize - fields_in_row; ++i) {
            res += "  ";
        }
        res += static_cast<char>((row + 1) < 10 ? ' ' : '0' + (row + 1) / 10);
        res += static_cast<char>('0' + (row + 1) % 10);
        res += "  ";
        for (int i = 0; i < fields_in_row; ++i) {
            const Cell& cell = board_[field++];
            if (cell.height == 0) {
                res += " .  ";
            } else {
                std::string s;
                if (cell.player == Player::kPlayer1) {
                    s += 'r';
                } else if (cell.player == Player::kPlayer2) {
                    s += 'w';
                } else {
                    s += 'n';
                }
                s += static_cast<char>('0' + cell.height);
                res += ' ';
                if (cell.player == Player::kPlayer1) {
                    res += minizero::utils::getColorText(s, minizero::utils::TextType::kBold, p1_fg, p1_bg);
                } else if (cell.player == Player::kPlayer2) {
                    res += minizero::utils::getColorText(s, minizero::utils::TextType::kBold, p2_fg, p2_bg);
                } else {
                    res += s; // neutral stack
                }
                res += ' ';
            }
        }
        if (row < kBoardSize - 1) {
            res += "  ";
            res += static_cast<char>('A' + kBoardSize + row);
            res += '\n';
            for (int i = 0; i < 2 * kBoardSize - fields_in_row; ++i) {
                res += "  ";
            }
            res += "    ";
            for (int i = 0; i < fields_in_row; ++i) {
                res += "    ";
            }
            res += " /";
            res += '\n';
        } else {
            res += "\n\n";
        }
    }
    assert(field == kHexFields);

    res += "History:";
    for (const TumbleweedAction& action : actions_) {
        res += ' ';
        res += action.toConsoleString();
    }
    res += '\n';
    return res;
}

// Similar to TumbleweedEnv::getActionFeatures(); I don't fully understand what this does.
std::vector<float> TumbleweedEnvLoader::getActionFeatures(const int pos, utils::Rotation rotation /* = utils::Rotation::kRotationNone */) const
{
    std::vector<float> action_features(kSquareFields, 0.0f);
    const int action_id =
        static_cast<size_t>(pos) < action_pairs_.size()
            ? action_pairs_[pos].first.getActionID()
            : utils::Random::randInt() % kHexFields;
    action_features[hex_to_square[action_id]] = 1.0f;
    return action_features;
}

std::vector<float> TumbleweedEnvLoader::getValue(const int pos) const
{
    return {getReturn()};
}

} // namespace minizero::env::tumbleweed
