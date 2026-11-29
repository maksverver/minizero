#pragma once

#include "base_env.h"
#include "configuration.h"
#include <string>
#include <vector>

namespace minizero::env::tumbleweed {

const std::string kName = "tumbleweed";
const int kNumPlayer = 2;
const int kNumSetupActions = 2;
const int kBoardSize = 6;
const int kNumInputChannels = 7;

constexpr int getHexFields(int board_size)
{
    return 3 * board_size * (board_size - 1) + 1;
}

constexpr int getSquareFields(int board_size)
{
    return (2 * board_size - 1) * (2 * board_size - 1);
}

const int kHexFields = getHexFields(kBoardSize);
const int kSquareFields = getSquareFields(kBoardSize);

// Currently board size is fixed to 6
static_assert(kBoardSize == 6);
static_assert(kHexFields == 91);
static_assert(kSquareFields == 121);

class TumbleweedAction : public BaseAction {
public:
    TumbleweedAction() : BaseAction() {}
    TumbleweedAction(int action_id, Player player) : BaseAction(action_id, player) {}
    TumbleweedAction(const std::vector<std::string>& action_string_args, int board_size = minizero::config::env_board_size);
    inline Player nextPlayer() const override { return getNextPlayer(getPlayer(), kNumPlayer); }
    std::string toConsoleString() const override;
};

struct Cell {
    Player player = Player::kPlayerNone;
    int height = 0;
    int los[2] = {0, 0};

    inline int& getLoS(Player p)
    {
        switch (p) {
            case Player::kPlayer1: return los[0];
            case Player::kPlayer2: return los[1];
            default: abort();
        }
    }
    inline const int& getLoS(Player p) const { return const_cast<Cell*>(this)->getLoS(p); }
};

class TumbleweedEnv : public BaseEnv<TumbleweedAction> {
public:
    TumbleweedEnv();
    void reset() override;
    void setUp() override;
    bool act(const TumbleweedAction& action) override;
    bool act(const std::vector<std::string>& action_string_args) override;
    std::vector<TumbleweedAction> getLegalActions() const override;
    bool isLegalAction(const TumbleweedAction& action) const override;
    inline bool isTerminal() const override { return winner_ != Player::kPlayerNone; }
    float getReward() const override { return 0.0f; }
    float getEvalScore(bool is_resign = false) const override;
    std::vector<float> getFeatures(utils::Rotation rotation = utils::Rotation::kRotationNone) const override;
    std::vector<float> getActionFeatures(const TumbleweedAction& action, utils::Rotation rotation = utils::Rotation::kRotationNone) const override;
    inline int getNumInputChannels() const override { return kNumInputChannels; }
    inline int getPolicySize() const override { return kHexFields; }
    std::string toString() const override;
    inline std::string name() const override { return kName + "_" + std::to_string(kBoardSize); }
    inline int getNumPlayer() const override { return kNumPlayer; }
    inline Player getWinner() const { return winner_; }
    inline const std::vector<Cell>& getBoard() const { return board_; }
    inline int getRotatePosition(int position, utils::Rotation rotation) const override { return position; }
    inline int getRotateAction(int action_id, utils::Rotation rotation) const override { return action_id; }
    inline int getNumSetupActions() const override { return kNumSetupActions; }

    inline int getBoardSize() const { return kBoardSize; }
    inline int getNumActionFeatureChannels() const override { return 1; }
    inline int getInputChannelHeight() const override { return getBoardSize() * 2 - 1; }
    inline int getInputChannelWidth() const override { return getBoardSize() * 2 - 1; }
    inline int getHiddenChannelHeight() const override { return getInputChannelHeight(); }
    inline int getHiddenChannelWidth() const override { return getInputChannelWidth(); }
    inline int getDiscreteValueSize() const override { return 1; }

    static void setUpEnv() { config::env_board_size = kBoardSize; }

private:
    std::vector<Cell> board_;
    // std::array<int, 2> territory = {0, 0};
    Player winner_ = Player::kPlayerNone;
};

class TumbleweedEnvLoader : public BaseBoardEnvLoader<TumbleweedAction, TumbleweedEnv> {
public:
    std::vector<float> getActionFeatures(const int pos, utils::Rotation rotation = utils::Rotation::kRotationNone) const override;
    std::vector<float> getValue(const int pos) const override;
    inline std::string name() const override { return kName + "_" + std::to_string(getBoardSize()); }
    inline int getPolicySize() const override { return getHexFields(getBoardSize()); }
    inline int getRotatePosition(int position, utils::Rotation rotation) const override { return position; }
    inline int getRotateAction(int action_id, utils::Rotation rotation) const override { return action_id; }
};

} // namespace minizero::env::tumbleweed
