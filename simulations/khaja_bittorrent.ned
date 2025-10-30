


package khaja_bittorrent2.simulations;

channel P2P extends ned.DatarateChannel {
    datarate = 100Mbps;
    delay = 0.2ms;
}

simple Peer {
    parameters:
        int address;
        int trackerAddr;
        bool isSeeder = default(false);
        @display("i=device/laptop");
    gates:
        inout peerPort[];
        inout trackerPort;
}

simple Tracker {
    parameters:
        int address;
        @display("i=device/server");
    gates:
        inout ppp[];
}

network BitTorrentNet {
    submodules:
        tracker: Tracker {
            parameters:
                address = 1;
                @display("p=400,200");
        }
        peer2: Peer {
            parameters:
                address = 2;
                trackerAddr = 1;
                isSeeder = true;
                @display("p=100,100");
        }
        peer3: Peer {
            parameters:
                address = 3;
                trackerAddr = 1;
                isSeeder = false;
                @display("p=700,100");
        }
        peer4: Peer {
            parameters:
                address = 4;
                trackerAddr = 1;
                isSeeder = false;
                @display("p=100,400");
        }
        peer5: Peer {
            parameters:
                address = 5;
                trackerAddr = 1;
                isSeeder = false;
                @display("p=700,400");
        }

    connections:

        peer2.trackerPort <--> P2P <--> tracker.ppp++;
        peer3.trackerPort <--> P2P <--> tracker.ppp++;
        peer4.trackerPort <--> P2P <--> tracker.ppp++;
        peer5.trackerPort <--> P2P <--> tracker.ppp++;

        peer2.peerPort++ <--> P2P <--> peer3.peerPort++;
        peer2.peerPort++ <--> P2P <--> peer4.peerPort++;
        peer2.peerPort++ <--> P2P <--> peer5.peerPort++;

        peer3.peerPort++ <--> P2P <--> peer4.peerPort++;
        peer3.peerPort++ <--> P2P <--> peer5.peerPort++;

        peer4.peerPort++ <--> P2P <--> peer5.peerPort++;
}
