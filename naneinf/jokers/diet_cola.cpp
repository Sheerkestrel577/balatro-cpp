// PATTERN: SELF_SOLD grants a TAG.
#include "../balatro.hpp"

namespace {

class DietCola : public Joker {
public:
    void interact(Balatro& g, int type, const EventData&, bool) override {
        if (type != SELF_SOLD) return;
        // A Double Tag is a held tag that copies the NEXT tag gained. It has
        // to land in the same counter a skipped Double Tag uses, or the
        // skip never sees it. (Real log, BG8P4L4K step 955: two Diet Colas
        // sold, then a Voucher Tag skip -> three Voucher Tags.)
        ++g.pendingDoubleTags;
    }
};
REGISTER_JOKER(DietCola, "Diet Cola", 2, 6)

}  // namespace
