// PATTERN: per-round random hand target, pays on match.
//
// Verified against card.lua (balatro-src, asset-main):
//  * set_ability (~L311): initial target rolled when the CARD IS CREATED,
//    pool = VISIBLE hands only, pseudoseed('to_do').
//  * calculate_joker, end_of_round (~L2975): reroll guarded by
//    `not context.blueprint` (copies don't reroll); pool = visible hands
//    EXCLUDING the current target, so the target always changes.
//  * calculate_joker, context.before (~L3491): pays $4 when
//    scoring_name == target. NO blueprint guard -> Blueprint/Brainstorm
//    copies DO pay, keyed to this joker's target. Money lands before
//    scoring (Bull sees it).
//
// Pool order: pairs(G.GAME.hands) order, i.e. the Lua table's hash order,
//   NOT enum or alphabetical order. Taken from the real log (20 of 20 rolls
//   reproduced) — see Balatro::rollToDoHand for the two unconfirmed slots.
// Timing: the game draws from 'to_do' when the card is GENERATED
//   (set_ability), even if it is never bought. The shop and Buffoon packs
//   now roll on sight and hand the result over on purchase; a To Do List
//   made any other way rolls when it joins the jokers, which is the same
//   moment.
#include "../balatro.hpp"
#include "../keys.hpp"

namespace {

class ToDoList : public Joker {
    int want_ = -1;                       // -1 = not yet rolled

    // Both draws go through Balatro::rollToDoHand, which uses the game's own
    // hand-table order (the old enum order reproduced 0 of 20 real rolls).
    void roll(Balatro& g, bool excludeCurrent) {
        want_ = g.rollToDoHand(excludeCurrent ? want_ : -1);
    }

public:
    // Bought from a shop or pack: the target was rolled when the card first
    // appeared, so take that value instead of rolling again.
    void setCreationRoll(int v) override { if (v >= 0) want_ = v; }

    void interact(Balatro& g, int type, const EventData&, bool isCopy) override {
        if (type == JOKERS_CHANGED) {     // fires right after addJoker()
            if (!isCopy && want_ < 0) roll(g, false);
            return;
        }
        if (type == ROUND_END) {
            if (!isCopy) roll(g, true);   // not context.blueprint
            return;
        }
        if (type != HAND_DETERMINED) return;
        if (g.scoring.handType == want_) g.addMoney(4);   // copies pay too
    }
};
REGISTER_JOKER(ToDoList, "To Do List", 1, 4)

}  // namespace
