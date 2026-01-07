# Snake Game - C++ & SFML

A classic Snake game built with **C++** and **SFML**, featuring modern enhancements like special food items, obstacles, score tracking, and multiple difficulty levels. Demonstrates practical use of data structures (linked lists, vectors) in game development.

## 🎮 Features
- **Three difficulty levels** (Easy, Medium, Hard)
- **Special timed food items** for bonus points
- **Dynamic obstacles** increasing challenge
- **Score tracking** with persistent data storage (`game_data.txt`)
- **Graphical UI** with multiple screens (welcome, rules, difficulty selection)
- **Real-time score & time display**

## 🛠️ Tech Stack
- **C++17** with STL
- **SFML 2.5+** (Graphics, Audio, Window modules)
- **Data Structures**: Linked List (snake body), Vectors, Classes

## 📁 Project Structure
```
SnakeGame/
├── main.cpp              # Main game loop
├── assets/               # Images, fonts
└── game_data.txt         # Player scores storage
```

## 🚀 Quick Setup
### Windows (MinGW)
```bash
g++ main.cpp -o SnakeGame.exe -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio -I"SFML\include" -L"SFML\lib"
```

### Linux
```bash
sudo apt install libsfml-dev
g++ main.cpp -o SnakeGame -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
```

## 🎯 How to Play
- **Arrow Keys**: Control snake direction
- **Enter**: Start/select options
- **Eat food** to grow and score
- **Avoid** walls, obstacles, and yourself
- **Golden food** = bonus points (disappears in 7s)

## 📊 Data Saved
```
Player: hadiqa, Score: 6, Time: 44.6 seconds
Player: faiza, Score: 1, Time: 9.8 seconds
```

## 👥 Contributors
- **Hadiqa Mehmood** (02-235232-007)
- **Faiza Altaf** (02-235232-036)

## 📚 Course
- **Data Structure & Algorithm Lab (CSL-221)**
- BS(IT), Fall 2024, Bahria University
- Instructor: Ms. Faiza Khan

---

**⭐ Classic snake gameplay with modern features!**
