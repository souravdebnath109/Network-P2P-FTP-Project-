


#define TOTAL_PIECES 4
#define HASH_SUCCESS_RATE 0.95
#include <omnetpp.h>
#include "helpers.h"
#include <sstream>
#include <vector>
#include <set>
#include <map>
#include <climits>

using namespace omnetpp;
using namespace std;

class Peer : public cSimpleModule {
  private:
    int addr;
    int trackerAddr;
    bool isSeeder;
    cMessage *startEvt = nullptr;

    set<long> ownedPieces;
    set<long> requestedPieces;
    map<long, int> peerGateMap;
    vector<long> knownPeers;
    map<int, int> pieceAvailability;

  protected:
    void initialize() override {
        addr = par("address");
        trackerAddr = par("trackerAddr");
        isSeeder = par("isSeeder");

        buildPeerGateMap();

        startEvt = new cMessage("start");
        scheduleAt(simTime() + uniform(0.1, 0.3), startEvt);

        if (isSeeder) {
            for (int i = 0; i < TOTAL_PIECES; i++)
                ownedPieces.insert(i);
            EV_INFO << "Peer " << addr << " initialized as SEEDER with "
                    << TOTAL_PIECES << " pieces\n";
        } else {
            EV_INFO << "Peer " << addr << " initialized as LEECHER with no pieces\n";
        }
    }

    void buildPeerGateMap() {
        int numPeerGates = gateSize("peerPort");
        for (int i = 0; i < numPeerGates; i++) {
            cGate *outGate = gate("peerPort$o", i);
            if (outGate->isConnected()) {
                cGate *destGate = outGate->getNextGate();
                cModule *destModule = destGate->getOwnerModule();
                if (destModule && strcmp(destModule->getName(), "tracker") != 0) {
                    long peerAddr = destModule->par("address");
                    peerGateMap[peerAddr] = i;
                    EV_INFO << "Peer " << addr << " mapped peer " << peerAddr
                            << " to gate " << i << "\n";
                }
            }
        }
    }

    void handleMessage(cMessage *msg) override {
        if (msg->isSelfMessage()) {
            auto *reg = mk("Register", BT_REGISTER, addr, trackerAddr);
            reg->addPar("isSeeder").setBoolValue(isSeeder);
            send(reg, "trackerPort$o");
            EV_INFO << "Peer " << addr << " sent registration to tracker\n";
            delete msg;
            return;
        }

        int kind = msg->getKind();
        long src = SRC(msg);

        if (kind == BT_PEERLIST) {
            string peersStr = msg->par("peerList").stringValue();
            EV_INFO << "Peer " << addr << " got peer list: " << peersStr << "\n";

            knownPeers.clear();
            stringstream ss(peersStr);
            string token;
            while (getline(ss, token, ',')) {
                if (!token.empty())
                    knownPeers.push_back(stol(token));
            }

            for (auto peerAddr : knownPeers) {
                if (peerGateMap.find(peerAddr) != peerGateMap.end()) {
                    auto *req = mk("HaveRequest", BT_PIECE_AVAILABILITY, addr, peerAddr);
                    send(req, "peerPort$o", peerGateMap[peerAddr]);
                    EV_INFO << "Peer " << addr << " requested piece availability from " << peerAddr << "\n";
                }
            }
        }

        else if (kind == BT_PIECE_AVAILABILITY) {
            string list;
            for (auto piece : ownedPieces)
                list += to_string(piece) + ",";

            auto *resp = mk("Have", BT_HAVE, addr, src);
            resp->addPar("pieceList").setStringValue(list.c_str());
            send(resp, "peerPort$o", peerGateMap[src]);
            EV_INFO << "Peer " << addr << " sent HAVE list to peer " << src << ": " << list << "\n";
        }

        else if (kind == BT_HAVE) {
            string piecesStr = msg->par("pieceList").stringValue();
            stringstream ss(piecesStr);
            string token;
            while (getline(ss, token, ',')) {
                if (!token.empty()) {
                    int pieceId = stoi(token);
                    pieceAvailability[pieceId]++;
                }
            }

            EV_INFO << "Peer " << addr << " updated piece availability table.\n";

            if (!isSeeder && !pieceAvailability.empty())
                requestRarestPiece();
        }

        else if (kind == BT_PIECE_REQUEST) {
            long pieceId = msg->par("pieceId").longValue();
            EV_INFO << "Peer " << addr << " received piece request for " << pieceId
                    << " from " << src << "\n";

            if (ownedPieces.count(pieceId)) {
                auto *resp = mk("PieceResponse", BT_PIECE_RESPONSE, addr, src);
                resp->addPar("pieceId").setLongValue(pieceId);
                send(resp, "peerPort$o", peerGateMap[src]);
                EV_INFO << "Peer " << addr << " sent piece " << pieceId
                        << " to peer " << src << "\n";
            } else {
                EV_WARN << "Peer " << addr << " does not have piece " << pieceId << "\n";
            }
        }

        else if (kind == BT_PIECE_RESPONSE) {
            long pieceId = msg->par("pieceId").longValue();
            EV_INFO << "Peer " << addr << " received piece " << pieceId
                    << " from " << src << "\n";

            if (verifyPieceHash(pieceId)) {
                ownedPieces.insert(pieceId);
                requestedPieces.erase(pieceId);
                EV_INFO << "Peer " << addr << " verified and accepted piece "
                        << pieceId << " (" << ownedPieces.size() << "/" << TOTAL_PIECES << ")\n";
            } else {
                EV_WARN << "Peer " << addr << " rejected piece " << pieceId << " (failed hash)\n";
                requestedPieces.erase(pieceId);
            }

            if (ownedPieces.size() < TOTAL_PIECES)
                requestRarestPiece();
            else
                EV_INFO << "Peer " << addr << " has downloaded all pieces!\n";
        }

        delete msg;
    }

    void requestRarestPiece() {
        if (pieceAvailability.empty()) return;

        int rarestPiece = -1;
        int minCount = INT_MAX;

        for (auto &entry : pieceAvailability) {
            int pieceId = entry.first;
            int count = entry.second;
            if (!ownedPieces.count(pieceId) && !requestedPieces.count(pieceId)) {
                if (count < minCount) {
                    minCount = count;
                    rarestPiece = pieceId;
                }
            }
        }

        if (rarestPiece == -1) {
            EV_INFO << "Peer " << addr << " already has all known pieces.\n";
            return;
        }

        if (!knownPeers.empty()) {
            long peerToRequest = knownPeers[intrand(knownPeers.size())];
            if (peerGateMap.find(peerToRequest) != peerGateMap.end()) {
                auto *req = mk("PieceRequest", BT_PIECE_REQUEST, addr, peerToRequest);
                req->addPar("pieceId").setLongValue(rarestPiece);
                send(req, "peerPort$o", peerGateMap[peerToRequest]);
                requestedPieces.insert(rarestPiece);
                EV_INFO << "Peer " << addr << " requested RAREST piece " << rarestPiece
                        << " (availability=" << minCount << ") from peer " << peerToRequest << "\n";
            }
        }
    }

    bool verifyPieceHash(long pieceId) {
        double r = uniform(0, 1);
        bool success = (r < HASH_SUCCESS_RATE);

        if (success)
            EV_INFO << "Peer " << addr << " hash verification SUCCESS for piece " << pieceId << "\n";
        else
            EV_WARN << "Peer " << addr << " hash verification FAILED for piece " << pieceId << "\n";

        return success;
    }

    void finish() override {
        cancelAndDelete(startEvt);
        EV_INFO << "Peer " << addr << " finished with " << ownedPieces.size() << " pieces.\n";
    }
};

Define_Module(Peer);
