// PATTERN: creates a Tarot on blind select.
#include "../balatro.hpp"
#include "../keys.hpp"

namespace {

class Cartomancer : public Joker {
public:
    void interact(Balatro& g, int type, const EventData&, bool isCopy) override {
        // card.lua setting_blind: there is NO blueprint guard, so a Blueprint
        // or Brainstorm copying Cartomancer makes a Tarot too (real log,
        // BG8P4L4K step 418: two Tarots, two draws on Tarotcar8).
        (void)isCopy;
        if (type != BLIND_SELECTED) return;
        g.createRandomConsumables(0, 1, keys::SRC_CARTOMANCER);
    }
};
REGISTER_JOKER(Cartomancer, "Cartomancer", 2, 6)

}  // namespace
