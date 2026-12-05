// PATTERN: duplicates a played card into hand AND deck.
#include "../balatro.hpp"

namespace {

class DNA : public Joker {
public:
    void interact(Balatro& g, int type, const EventData&, bool isCopy) override {
        // card.lua context.before: no blueprint guard, so every Blueprint /
        // Brainstorm copying DNA makes its own copy of the card. (Real log,
        // BG8P4L4K step 830: two Blueprints + DNA -> three copies.)
        (void)isCopy;
        if (type != HAND_DETERMINED) return;
        if (g.handsPlayedThisRound != 1) return;      // first hand only
        if (g.scoring.played.size() != 1) return;
        Card& c = g.addCard(*g.scoring.played[0]);
        g.hand.push_back(&c);
        // The copy is in the hand BEFORE the held-card pass of this very
        // hand, so Baron, Steel, Raised Fist and Mime all see it. (Real log,
        // BG8P4L4K step 1226: 8 held Kings + 2 copies -> 20 Baron triggers.)
        g.scoring.held.push_back(&c);
    }
};
REGISTER_JOKER(DNA, "DNA", 3, 8)

}  // namespace
