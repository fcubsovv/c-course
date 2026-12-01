# 📜 AKINATOR GENIE

Have you played Akinator game in childhood? Here is a realization of this game using full Binary Trees!

# BRIEF

### Features

See graphical dump of the database in graph.png

### Game has two modes:
-> Graphical mode (currently realized through raylib)
-> Terminal  mode (fully functioning gameplay but in terminal)

### Terminal Game

#### setting-up

```
int main(void) {

    Node TreeNode = {};

    ReadTreeFromFile(data_file, &TreeNode);


    PlayAkinatorGame(&TreeNode, akinator_terminal_game); //<----------CHANGE THIS LINE


    WriteTreeToFile(data_file, &TreeNode);
    return 0;
}
```
#### interface
![alt text](image.png)

### Visual Game

#### setting-up
```
PlayAkinatorGame(&TreeNode, akinator_visual_game); //<----------CHANGE THIS LINE
```
#### interface
![alt text](image-1.png)

### Brief

Both type of game have the same abilites.
Game-modes:

->Guess the character+add if answer is incorrect and user want to add new character to database

->Describe the character

->Compare two characters

->End the game


### Features

Both terminal and visual game support russian and english


# REPO STRUCTURE

```text
├── assets/                 #images, fonts, everything for visual part of visual mode
├── test-data/              #datasets examples
├── c/
│   └── gameplay-helpers/   #game-modes functions, system game messages realization
│   └── io/                 #input(read data from file)/output(save data to file, graphical dump of the database)
│   └── ui/                 #graphical part for visual mode (version for 11/2026 only raylib)
│   └── utils/              #helper files, global error dump
│   └── game.cpp            #main game file
├── h/
│   └── gameplay-helpers/
│   └── io/
│   └── ui/
│   └── utils/
│   └── game.h
│   └── tree_declaration.h  #tree node declaration
├── compile.sh              #recommended compile script
├── graph.png               #graphical dump of the database
├── main.cpp                #main launch file
```

# LAUNCH

dependencies:
```text
brew install graphviz
brew install raylib
```

Compile&launch:
```text
./compile.sh && ./main
```
