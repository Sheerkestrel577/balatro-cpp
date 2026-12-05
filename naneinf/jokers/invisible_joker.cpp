// PATTERN: SELF_SOLD + clone(). Needs 2 rounds first.
#include <algorithm>
#include <vector>
#include "../balatro.hpp"
#include "../keys.hpp"

namespace {

class InvisibleJoker : public Joker {
    int rounds_ = 0;
public:
    void interact(Balatro& g, int type, const EventData&, bool isCopy) override {
        if (type == ROUND_END && !isCopy) { ++rounds_; return; }
        if (type != SELF_SOLD || rounds_ < 2) return;
        // pseudorandom_element sorts the candidates by sort_id, so the draw
        // indexes the other jokers in CREATION order, not in the order they
        // sit. (Real log, BG8P4L4K step 1327: same draw, DNA not Blueprint.)
        std::vector<Joker*> others;
        for (auto& j : g.jokers)
            if (j.get() != this) others.push_back(j.get());
        if (others.empty()) return;
        std::sort(others.begin(), others.end(),
                  [](const Joker* a, const Joker* b) { return a->serial < b->serial; });
        Joker* pick = others[g.rng->randint(keys::kInvisible(), 0, (int)others.size() - 1)];
        auto copy = pick->clone();               // deep copy WITH state
        if (copy) {
            // copy_card strips the edition only when it is Negative; Foil,
            // Holographic and Polychrome are copied.
            if (copy->edition == ED_NEGATIVE) copy->edition = ED_NONE;
            copy->serial = 0;                    // a new card: new creation order
            g.addJoker(std::move(copy));
        }
    }
};
REGISTER_JOKER(InvisibleJoker, "Invisible Joker", 3, 8)

}  // namespace
