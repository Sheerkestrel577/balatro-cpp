// Raised Fist — adds DOUBLE the lowest held card's rank value to Mult.
//
// card.lua (context.individual, cardarea == G.hand): it is a PER-HELD-CARD
// effect, not a once-per-hand one. For every held card the joker looks for
// the lowest card in hand and, if the card being scored IS that card, adds
// 2 x its chip value to Mult. So:
//   * a Red Seal (or Mime) on that card triggers it again;
//   * it lands in the held-card pass, right after that card's own Steel
//     bonus and before later held cards — not in the joker pass;
//   * ties go to the LAST such card in hand order (the scan uses >=);
//   * Stone cards are skipped by the scan, debuffed cards are NOT: if the
//     lowest card is debuffed, nothing is added at all.
// Checked against the real log (BG8P4L4K step 958: two held Red Seal Kings,
// +40 Mult, total 98,565,184).
#include "../balatro.hpp"

namespace {
class RaisedFist : public Joker {
public:
    void interact(Balatro& g, int type, const EventData& ev, bool) override {
        if (type != CARD_HELD || !ev.card) return;
        const Card* raised = nullptr;
        int lowestId = 15;
        for (Card* c : g.scoring.held) {
            if (c->enhancement == ENH_STONE) continue;
            if (lowestId >= c->rank) { lowestId = c->rank; raised = c; }
        }
        if (raised != ev.card) return;
        g.scoring.mult = g.scoring.mult + BigNum(2.0 * raised->rankChips());
    }
};
REGISTER_JOKER(RaisedFist, "Raised Fist", 1, 5)
}  // namespace
