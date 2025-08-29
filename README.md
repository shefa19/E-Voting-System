# 🗳️ E-Voting System (C++ OOP Project)

<p align="center">
  <img src="https://raw.githubusercontent.com/shefa19/E-Voting-System/main/assets/e-vote-icon.png" alt="E-Voting" width="120" />
</p>

**A simple Object-Oriented Electronic Voting simulation written in C++ — built as a university OOP course project by _Shefaul Islam Shefa_.**

---

## 🔎 Project Overview

E-Voting System is a console-based program that simulates an electronic voting environment. It demonstrates core OOP concepts (inheritance, encapsulation, friend functions), file handling and use of STL containers (map, set) to manage candidates, voters and vote counts.

---

## ✨ Key Features

- Voter authentication using NID (National ID) from voters.txt
- Prevents multiple voting by tracking NIDs in voted.txt
- Admin panel protected with a password to view results and total registered voters
- Persistent vote storage in votes.txt and voted.txt
- Clean separation between Election and Admin classes (inheritance + friend function)

---

## 📂 Repository Structure

```
E-Voting-System/
├── E_Voting_System.cpp      # Main C++ source file
├── candidate.txt           # Candidate list (id + name)
├── voters.txt              # Registered voters (nid + name)
├── votes.txt               # Vote counts (name + count)
├── voted.txt               # Already voted NIDs (one per line)
├── README.md
└── .gitignore
```

---

## 🛠️ How to Build & Run

### Linux / macOS
```bash
# clone repo
git clone https://github.com/yourusername/E-Voting-System.git
cd E-Voting-System

# compile
g++ E_Voting_System.cpp -o voting

# run
./voting
```

### Windows (using MinGW / g++)
```bash
g++ E_Voting_System.cpp -o voting.exe
voting.exe
```

---

## ▶️ Program Flow (what user sees)

```
============================
       E-Voting System
============================
1. Voter Panel
2. Admin Panel
----------------------------
Enter choice:
```

---

## 🔐 Admin Password
- Default in code: shefa

---

## ✅ What I Learned

- Implemented OOP concepts: Inheritance, Encapsulation, Friend Function
- File I/O with ifstream/ofstream
- Usage of STL containers: map, set

---

## 🔧 Possible Enhancements

- Use hashed passwords and avoid hard-coded secrets
- Improve file format (JSON or SQLite) for safer data storage
- Add encryption for votes and voter data
- Implement unit tests
- Add web or GUI frontend for real-world demo

---

## ⚠️ Disclaimer

This is a learning/demonstration project — not production-ready.

---

## 📜 License

MIT License - see LICENSE file.

---

## ✉️ Author

Shefaul Islam Shefa  
Email: sishefa19@gmail.com
