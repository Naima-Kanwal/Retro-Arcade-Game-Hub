# Retro-Arcade-Game-Hub

🎮 Retro Arcade Game Hub
A mini gaming platform built to show how core data structures work inside a real application. Players register, pick a game, play it, and see their scores on a leaderboard and in a game history.
Every feature is powered by a data structure written by hand. No STL or library containers do the main work.

Data Structures Project · Institute of Space Technology, Islamabad, Department of Computing
Group 3: Aliza Khan (251301007) 
Naima Kanwal (251301036) 
Abira Farooqi (251301045)

Submitted to: Ma'am Ifrah Mansoor

📦 Two Versions
Version	File	Interface
C++ console	RetroArcadeHub.cpp	Text menu
Web	index.html	Graphical (HTML, CSS, JavaScript)
Both versions use the same logic and the same menu options: Register, Play, Leaderboard, History, Queue, Categories, Levels and DSA Demo.

🕹️ Games
Each game has Easy, Medium and Hard levels.

Snake: Arrow keys or WASD. Easy walls wrap around, Medium and Hard walls are deadly, and Hard uses a smaller board.
Tic-Tac-Toe: Player vs computer or player vs player. Undo is unlimited on Easy, limited to 2 on Medium and disabled on Hard.
Memory Match: Easy has 4 pairs, Medium 6 and Hard 8.

🧱 Data Structures Used
Data Structure	Class	Used For
Singly linked list	PlayerList	Registration, name search, duplicate check, leaderboard (bubble sort)
Singly linked list (head + tail)	HistoryList	Game history: show all, search by player, delete records
Queue (FIFO)	WaitingQueue	Multiplayer waiting room; the first two players start a match
Stack (LIFO)	MoveStack	Tic-Tac-Toe Undo
General tree (first-child / next-sibling)	GameTree	Game categories with preorder, inorder and postorder traversals
Undirected graph (adjacency list)	LevelGraph	Level map of 9 levels, BFS shortest path, DFS reachable levels
Integer queue	IntQueue	Helper queue inside BFS

✨ Features
Player registration with validation (3–15 characters, starts with a letter)
Leaderboard ranked by total score
Searchable game history with delete by player
Waiting queue for multiplayer Tic-Tac-Toe
Game category tree with three traversals
Level map drawn as a graph with BFS and DFS
DSA Demo screen that shows each data structure working step by step
Computer opponent for Tic-Tac-Toe (web version only)
Data saved in the browser's localStorage and rebuilt into linked lists on load (web version only)

🚀 How to Run
Web version
Download or clone this repository.
Open index.html in any modern browser. No installation is needed.
C++ console version
Requires a C++ compiler such as g++.

bash
g++ RetroArcadeHub.cpp -o RetroArcadeHub
./RetroArcadeHub          # Linux / macOS
RetroArcadeHub.exe        # Windows
🗂️ Project Structure
Retro-Arcade-Game-Hub/
├── RetroArcadeHub.cpp     # C++ console version
├── index.html             # Web version (HTML + CSS + JS in one file)
└── README.md

🏗️ Architecture
Front end (presentation): menus, game boards, tables, level map and animations, built with HTML, CSS, JavaScript (DOM, Canvas, SVG).
Back end (logic): registration rules, game engines, scoring, undo, queue handling and shortest-path search, all built on the hand-written data structures.
Storage: browser localStorage in the web version. The C++ version keeps everything in memory while it runs.

⚠️ Limitations
The web version stores data in one browser on one computer only (no shared server).
The level map has a fixed size of 9 levels (the C++ graph holds at most 12).
Player lookup uses linear search.
The leaderboard uses bubble sort, which is O(n²).

🔮 Future Work
Replace bubble sort with merge sort, or keep players in a BST or heap.
Add a server and database so scores are shared between computers.
Add more games and levels as new graph vertices and tree nodes.

👩‍💻 Team
Name	Roll No.
Aliza Khan	251301007
Naima Kanwal	251301036
Abira Farooqi	251301045
