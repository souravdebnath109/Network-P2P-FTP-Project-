# BitTorrent P2P File Sharing Simulation using OMNeT++

📡 **Course:** CSE 4106 – Computer Networks Laboratory  
🎓 **Department:** Computer Science and Engineering  
🏫 **University:** Khulna University of Engineering & Technology (KUET)  

---

## 📌 Project Overview

This project presents a **simulation of the BitTorrent Peer-to-Peer (P2P) file sharing protocol** using **OMNeT++**, a discrete-event network simulation framework.

The simulation demonstrates how BitTorrent efficiently distributes files by:
- Splitting files into pieces
- Sharing pieces among peers
- Using a **tracker-based architecture**
- Applying the **rarest-first piece selection algorithm**
- Ensuring **data integrity via hash verification**

Real-time visualization is shown using **OMNeT++ Qtenv**, allowing clear observation of peer behavior and protocol workflow.

---

## 🧠 Key Features

- ✔ Tracker-based peer registration and discovery  
- ✔ Full-mesh peer-to-peer topology  
- ✔ Seeder and leecher roles  
- ✔ Rarest-first piece selection strategy  
- ✔ Hash-based piece verification (95% success rate)  
- ✔ Dynamic leecher → seeder transition  
- ✔ Real-time visualization in OMNeT++ Qtenv  

---

## 🗂️ Project File Structure

```text
khaja_bittorrent2/
├── src/
│   ├── Peer.cc
│   ├── Tracker.cc
│   ├── Router.cc
│   └── helpers.h
├── simulations/
│   ├── khaja_bittorrent.ned
│   ├── omnetpp.ini
│   └── package.ned
├── results/
│   └── simulation logs & vectors
└── Makefile
```

📁 **Figure: Project File Structure**  
<img width="548" height="350" alt="Screenshot 2025-12-23 141232" src="https://github.com/user-attachments/assets/ea8e6b41-878d-479f-9432-d4a505858bc8" />



---

## 🖧 Network Topology

- **1 Tracker**
- **4 Peers**
  - 1 Seeder (initially owns all file pieces)
  - 3 Leechers (start with no pieces)
- **Full-mesh peer connectivity**
- **Bandwidth:** 100 Mbps  
- **Delay:** 0.2 ms  

📌 **Complete Network Topology**  
![Network Topology](images/figure9_topology.png)

---

## ⚙️ Simulation Workflow

### 🔹 Phase 1: Initialization

Peers initialize with assigned roles and piece ownership.

<img width="483" height="302" alt="Screenshot 2025-12-23 141257" src="https://github.com/user-attachments/assets/668f9fe2-c15e-4139-8635-97ee2fe9a0d4" />


---

### 🔹 Phase 2: Registration

Peers register with the tracker to announce their presence.

<img width="481" height="294" alt="image" src="https://github.com/user-attachments/assets/e8ba6686-d3e2-409a-9232-b15fb5c569bd" />

---

### 🔹 Phase 3: Peer List Distribution

The tracker shares peer lists for discovery.

<img width="484" height="300" alt="image" src="https://github.com/user-attachments/assets/a5bb2623-0d54-4cec-8cdc-15e46a977427" />

---

### 🔹 Phase 4: Piece Availability Exchange

Peers exchange `HAVE` messages to announce owned pieces.

<img width="481" height="301" alt="Screenshot 2025-12-23 141854" src="https://github.com/user-attachments/assets/fddfb041-6f5d-42a7-854b-a8fdca6b055e" />

---

### 🔹 Phase 5: Rarest-First Piece Selection

Each peer requests the least available piece to ensure balanced distribution.

<img width="481" height="299" alt="image" src="https://github.com/user-attachments/assets/7877e0ed-a762-482b-96eb-acfd2f6611e9" />

---

### 🔹 Phase 6: Piece Transfer & Verification

Pieces are transferred and verified using hash checks.

<img width="483" height="291" alt="image" src="https://github.com/user-attachments/assets/4e58a847-ffaa-45cc-903f-9cc404710cfc" />

---

### 🔹 Phase 7: Download Completion

Leechers become seeders after receiving all pieces.

<img width="482" height="301" alt="image" src="https://github.com/user-attachments/assets/ab884441-605d-41a2-81bb-2c7388e00a5b" />

---

## 📊 Performance Metrics

| Metric             | Value      |
| ------------------ | ---------- |
| Simulation Time    | 30 seconds |
| Number of Peers    | 4          |
| File Pieces        | 4          |
| Hash Success Rate  | 95%        |
| Bandwidth          | 100 Mbps   |
| Latency            | 0.2 ms     |
| Final Seeder Count | 4          |

---

## ▶️ How to Run the Simulation

### 💻 Windows (MinGW Environment)

```bash
cd /e/network_project/omnetpp-6.2.0-windows-x86_64/
opp_makemake -f --deep
make
./khaja_bittorrent2 -u Qtenv -c General
```

The **Qtenv GUI** will visualize peer interactions in real time.

---

## 📈 Results & Analysis

- All peers successfully completed file downloads
- Rarest-first algorithm ensured balanced load distribution
- Hash verification handled corrupted pieces via re-requests
- Tracker efficiently managed peer discovery
- Simulation closely matches theoretical BitTorrent behavior

---

## 🚀 Conclusion

This project successfully demonstrates the **core mechanisms of BitTorrent P2P file sharing**, including decentralized collaboration, efficient piece distribution, and data integrity assurance.

It provides a strong **educational foundation** for understanding:
- Distributed systems
- Peer-to-peer networking
- Protocol simulation using OMNeT++

---

## 📚 References

1. A. Varga, *The OMNeT++ Discrete Event Simulation System*, 2001  
2. B. Cohen, *Incentives Build Robustness in BitTorrent*, 2003  
3. A. S. Tanenbaum, *Computer Networks*, 5th Edition  
4. Kurose & Ross, *Computer Networking: A Top-Down Approach*  

---

⭐ **If you find this project helpful, consider giving it a star!**

