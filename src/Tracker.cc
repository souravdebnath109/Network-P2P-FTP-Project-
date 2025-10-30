

#include <omnetpp.h>
#include "helpers.h"
#include <map>
#include <set>
#include <vector>
#include <string>

using namespace omnetpp;
using namespace std;

class Tracker : public cSimpleModule {
  private:
    map<long, int>  peers;
    map<long, bool> peerType;
    map<long, set<int>> peerPieces;

  protected:
    void handleMessage(cMessage *msg) override {
        long src = SRC(msg);

        if (msg->getKind() == BT_REGISTER) {
            bool seed = msg->par("isSeeder").boolValue();
            int gateIndex = msg->getArrivalGate()->getIndex();

            peers[src] = gateIndex;
            peerType[src] = seed;


            if (seed) {
                set<int> all;
                for (int i = 0; i < 4; ++i) all.insert(i);
                peerPieces[src] = all;
            } else {
                peerPieces[src] = {};
            }

            EV_INFO << "Tracker: registered peer " << src
                    << (seed ? " (seeder)" : " (leecher)")
                    << " on gate " << gateIndex << "\n";

            auto *resp = mk("PeerList", BT_PEERLIST, par("address"), src);
            string list;
            for (auto &p : peers) {
                if (p.first != src)
                    list += to_string(p.first) + ",";
            }
            resp->addPar("peerList").setStringValue(list.c_str());
            send(resp, "ppp$o", gateIndex);
        } else {
            EV_WARN << "Tracker: unknown message kind " << msg->getKind() << " from " << src << "\n";
        }

        delete msg;
    }
};

Define_Module(Tracker);
