
#ifndef HELPERS_H_
#define HELPERS_H_

#include <omnetpp.h>
using namespace omnetpp;

enum {
    BT_HELLO = 10,
    BT_PIECE_REQUEST = 11,
    BT_PIECE_RESPONSE = 12,
    BT_REGISTER = 13,
    BT_PEERLIST = 14,
    //newly added
    BT_HAVE = 15,
    BT_PIECE_AVAILABILITY = 16
};

static cMessage* mk(const char* name, int kind, long src, long dst) {
    auto *m = new cMessage(name, kind);
    m->addPar("src").setLongValue(src);
    m->addPar("dst").setLongValue(dst);
    return m;
}

static inline long SRC(cMessage *m){ return m->par("src").longValue(); }
static inline long DST(cMessage *m){ return m->par("dst").longValue(); }

#endif
