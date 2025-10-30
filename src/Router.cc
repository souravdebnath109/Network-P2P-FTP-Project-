

#include <omnetpp.h>
#include <vector>
#include <sstream>
using namespace omnetpp;
using namespace std;

class Router : public cSimpleModule {
protected:
    void handleMessage(cMessage *msg) override {
        long dst = msg->par("dst").longValue();


        int gateIndex = -1;

        if (dst == 2) gateIndex = 0;
        else if (dst == 3) gateIndex = 1;
        else if (dst == 4) gateIndex = 2;
        else if (dst == 1) gateIndex = 3;

        if (gateIndex >= 0) {
            EV_INFO << "Router: forwarding message to address " << dst << " via gate " << gateIndex << "\n";
            send(msg, "pppg$o", gateIndex);
        } else {
            EV_WARN << "Router: unknown destination address " << dst << "\n";
            delete msg;
        }
    }
};

Define_Module(Router);
