// consumables/tarots.cpp — all 22 Tarot cards.
// Targeting comes from g.sel.cards (selection order matters for Death).
// Tarots mutate card FACTS — allowed; they change what a card IS.
#include "../balatro.hpp"
#include "../keys.hpp"

namespace {

struct Converter : public Consumable {
    int maxCards;
    explicit Converter(int n) : maxCards(n) {}
    bool canUse(const Balatro& g) const override {
        return !g.sel.cards.empty() && (int)g.sel.cards.size() <= maxCards;
    }
};

#define CONVERT_TAROT(Cls, Name, N, Cost, BODY)                        \
    class Cls : public Converter {                                     \
    public:                                                            \
        Cls() : Converter(N) {}                                        \
        void use(Balatro& g) override {                                \
            for (int i : g.sel.cards) { Card* c = g.hand[i]; BODY }     \
            g.clearSelectionAfterUse();                                \
        }                                                              \
    };                                                                 \
    REGISTER_CONSUMABLE(Cls, Name, 0, Cost)

// Changing a card's enhancement goes through Card:set_ability, which rebuilds
// the ability table and DROPS `played_this_ante`. So a card that was played
// this ante and then enhanced is no longer debuffed by The Pillar. (Real log,
// BG8P4L4K: 4D played at step 596, made Stone by The Tower at 599, not
// debuffed under The Pillar at 650.)
CONVERT_TAROT(TheMagician,   "The Magician",   2, 3, c->enhancement = ENH_LUCKY; c->playedThisAnte = false;)
CONVERT_TAROT(TheEmpress,    "The Empress",    2, 3, c->enhancement = ENH_MULT; c->playedThisAnte = false;)
CONVERT_TAROT(TheHierophant, "The Hierophant", 2, 3, c->enhancement = ENH_BONUS; c->playedThisAnte = false;)
CONVERT_TAROT(TheLovers,     "The Lovers",     1, 3, c->enhancement = ENH_WILD; c->playedThisAnte = false;)
CONVERT_TAROT(TheChariot,    "The Chariot",    1, 3, c->enhancement = ENH_STEEL; c->playedThisAnte = false;)
CONVERT_TAROT(Justice,       "Justice",        1, 3, c->enhancement = ENH_GLASS; c->playedThisAnte = false;)
CONVERT_TAROT(TheDevil,      "The Devil",      1, 3, c->enhancement = ENH_GOLD; c->playedThisAnte = false;)
CONVERT_TAROT(TheTower,      "The Tower",      1, 3, c->enhancement = ENH_STONE; c->playedThisAnte = false;)
CONVERT_TAROT(TheStar,       "The Star",       3, 3, c->suit = DIAMONDS;)
CONVERT_TAROT(TheMoon,       "The Moon",       3, 3, c->suit = CLUBS;)
CONVERT_TAROT(TheSun,        "The Sun",        3, 3, c->suit = HEARTS;)
CONVERT_TAROT(TheWorld,      "The World",      3, 3, c->suit = SPADES;)
CONVERT_TAROT(Strength,      "Strength",       2, 3,
              c->rank = (c->rank == 14) ? 2 : c->rank + 1;)

class TheHangedMan : public Consumable {
public:
    bool canUse(const Balatro& g) const override {
        return !g.sel.cards.empty() && g.sel.cards.size() <= 2;
    }
    void use(Balatro& g) override {
        for (int i : g.sel.cards) g.destroyCardLater(*g.hand[i]);
        g.clearSelectionAfterUse();
        g.runDestructionWindow();
    }
};
REGISTER_CONSUMABLE(TheHangedMan, "The Hanged Man", 0, 3)

class Death : public Consumable {
public:
    bool canUse(const Balatro& g) const override { return g.sel.cards.size() == 2; }
    void use(Balatro& g) override {
        Card* left  = g.hand[g.sel.cards[0]];
        Card* right = g.hand[g.sel.cards[1]];
        int keepId = left->id;
        *left = *right;
        left->id = keepId;
        g.clearSelectionAfterUse();
    }
};
REGISTER_CONSUMABLE(Death, "Death", 0, 3)

class TheHermit : public Consumable {
public:
    bool canUse(const Balatro&) const override { return true; }
    void use(Balatro& g) override {
        int gain = g.money > 0 ? g.money : 0;
        if (gain > 20) gain = 20;
        g.addMoney(gain);
    }
};
REGISTER_CONSUMABLE(TheHermit, "The Hermit", 0, 3)

class Temperance : public Consumable {
public:
    bool canUse(const Balatro&) const override { return true; }
    void use(Balatro& g) override {
        int total = 0;
        for (auto& j : g.jokers) total += j->sellValue();
        if (total > 50) total = 50;
        g.addMoney(total);
    }
};
REGISTER_CONSUMABLE(Temperance, "Temperance", 0, 3)

class TheEmperor : public Consumable {
public:
    // Creators need ROOM: this card is consumed first (freeing its own slot),
    // so "room" means at least one free slot after that.
    bool canUse(const Balatro& g) const override {
        return isHeld(g) || (int)g.consumables.size() < g.mods.consumableSlots;
    }
    void use(Balatro& g) override { g.createRandomConsumables(0, 2, keys::SRC_EMPEROR); }
};
REGISTER_CONSUMABLE(TheEmperor, "The Emperor", 0, 3)

class TheHighPriestess : public Consumable {
public:
    bool canUse(const Balatro& g) const override {
        return isHeld(g) || (int)g.consumables.size() < g.mods.consumableSlots;
    }
    void use(Balatro& g) override { g.createRandomConsumables(1, 2, keys::SRC_PRIESTESS); }
};
REGISTER_CONSUMABLE(TheHighPriestess, "The High Priestess", 0, 3)

class Judgement : public Consumable {
public:
    bool canUse(const Balatro& g) const override {
        return (int)g.jokers.size() < g.mods.jokerSlots;
    }
    void use(Balatro& g) override { g.createRandomJoker(keys::SRC_JUDGEMENT); }
};
REGISTER_CONSUMABLE(Judgement, "Judgement", 0, 3)

class TheFool : public Consumable {
public:
    bool canUse(const Balatro& g) const override {
        return g.lastTarotIdx >= 0
            && (isHeld(g) || (int)g.consumables.size() < g.mods.consumableSlots);
    }
    void use(Balatro& g) override { g.grantConsumable(g.lastTarotIdx); }
};
REGISTER_CONSUMABLE(TheFool, "The Fool", 0, 3)

// 1 in 4: give a random EDITIONLESS joker Foil, Holographic or Polychrome.
// card.lua use_consumeable — three draws, all on 'wheel_of_fortune':
//   1. pseudorandom < normal/4            (Oops! All 6s doubles the odds)
//   2. pseudorandom_element(editionless jokers, sorted by sort_id)
//   3. poll_edition(key, nil, no_neg, GUARANTEED):  > 0.85 Polychrome,
//      > 0.5 Holographic, otherwise Foil
// A miss ("Nope!") makes only draw 1. Checked against the real log
// (BG8P4L4K step 93: three draws; step 599: one).
class TheWheelOfFortune : public Consumable {
public:
    bool canUse(const Balatro& g) const override { return g.hasEditionlessJoker(); }
    void use(Balatro& g) override {
        if (!g.chance(keys::wheelOfFortune(), 1, 4)) return;
        Joker* j = g.pickEditionlessJoker(keys::wheelOfFortune());
        if (!j) return;
        double e = g.rng->random(keys::wheelOfFortune());
        j->edition = e > 0.85 ? ED_POLY : e > 0.5 ? ED_HOLO : ED_FOIL;
        g.refreshCosts();                 // an edition raises the sell value
    }
};
REGISTER_CONSUMABLE(TheWheelOfFortune, "The Wheel of Fortune", 0, 3)

}  // namespace
