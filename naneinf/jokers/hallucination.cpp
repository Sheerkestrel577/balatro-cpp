// PATTERN: PACK_OPENED hook + chance. 1 in 2 for a Tarot.
#include "../balatro.hpp"
#include "../keys.hpp"

namespace {

class Hallucination : public Joker {
public:
    void interact(Balatro& g, int type, const EventData&, bool) override {
        if (type != PACK_OPENED) return;
        // card.lua: the roll is made ONLY when there is room for the Tarot,
        // and the Tarot is drawn with source 'hal' (stream Tarothal<ante>),
        // not the Arcana pack's stream. Checked against the real log.
        if ((int)g.consumables.size() >= g.mods.consumableSlots) return;
        if (g.chance(keys::kHallucination(g.ante), 1, 2))
            g.createRandomConsumables(0, 1, keys::SRC_HALLUCINATION);
    }
};
REGISTER_JOKER(Hallucination, "Hallucination", 1, 4)

}  // namespace
