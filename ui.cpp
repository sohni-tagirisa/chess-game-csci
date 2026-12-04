
#include "ui.h"
#include <iostream>
#include <sstream>
#include <cctype>
#include <string>

using namespace std;

// Convert a string to lowercase

static string toLower(const string& s){

    string out = s;

    for(size_t i = 0; i < out.size(); i++){
        out[i] = tolower(static_cast<unsigned char>(out[i]));
    }

    return out;
}


// Remove extra whitespace from the beginning and end

static string trim(const string& s){

    size_t start = s.find_first_not_of(" \t\r\n");

    if(start == string::npos){
        return "";
    }

    size_t end = s.find_last_not_of(" \t\r\n");

    return s.substr(start, end - start + 1);
}


// Get the name of a piece based on its symbol

static string pieceName(char symbol){

    symbol = tolower(static_cast<unsigned char>(symbol));

    if(symbol == 'k'){
        return "King";
    }

    else if(symbol == 'r'){
        return "Rook";
    }

    else if(symbol == 'b'){
        return "Bishop";
    }

    else if(symbol == 'n'){
        return "Knight";
    }

    else if(symbol == 'p'){
        return "Pawn";
    }

    return "piece";
}


// Display welcome message

void UI::showWelcome() const{

    cout << "Welcome to Mini Chess!" << endl;
}


// Display instructions

void UI::showInstructions() const{

    cout << endl;

    cout << "How to play:" << endl;

    cout << "1. The board is 5x5. Columns are a-e, rows are 1-5." << endl;

    cout << "2. White (uppercase) starts at the bottom, Black (lowercase) at the top." << endl;

    cout << "3. Pieces: K = King, R = Rook, B = Bishop, N = Knight, P = Pawn." << endl;

    cout << "4. Enter a starting and ending square, for example: b2 b3." << endl;

    cout << "5. Capture the other player's King to win." << endl;

    cout << "6. Type 'help' to see the instructions or 'quit' to exit." << endl;

    cout << endl;
}


// Display the board

void UI::showBoard(const char grid[UI_BOARD_SIZE][UI_BOARD_SIZE]) const{

    cout << endl;
    cout << "    a b c d e" << endl;
    cout << "  +-----------+" << endl;

    // Iterate through each row

    for(int row = 0; row < UI_BOARD_SIZE; row++){

        // Board labels start at 5 and decrease to 1

        int rank = UI_BOARD_SIZE - row;

        cout << rank << " | ";

        // Iterate through each column

        for(int col = 0; col < UI_BOARD_SIZE; col++){

            cout << grid[row][col] << " ";
        }

        cout << "| " << rank << endl;
    }

    cout << "  +-----------+" << endl;
    cout << "    a b c d e" << endl;
    cout << endl;
}


// Display whose turn it is

void UI::showTurn(const string& playerName) const{

    cout << playerName << "'s turn." << endl;
}


// Display error message

void UI::showError(const string& message) const{

    cout << "Error: " << message << endl;
}


// Display when a piece is captured

void UI::showCapture(const string& playerName, char capturedSymbol) const{

    cout << playerName << " captured a "
         << pieceName(capturedSymbol) << "!" << endl;
}


// Display the winner

void UI::showWinner(const string& playerName) const{

    cout << playerName << " captured the King and wins!" << endl;
}


// Convert a square into row and column indices

bool UI::parseSquare(const string& square, Position& pos){

    // A square must contain exactly two characters

    if(square.size() != 2){
        return false;
    }

    char file = tolower(static_cast<unsigned char>(square[0]));
    char rank = square[1];
    
    // Check if the column is valid

    if(file < 'a' || file >= 'a' + UI_BOARD_SIZE){
        return false;
    }

    // Check if the row is valid

    if(rank < '1' || rank >= '1' + UI_BOARD_SIZE){
        return false;
    }

    // Convert the characters into array indices

    pos.row = UI_BOARD_SIZE - (rank - '0');
    pos.col = file - 'a';

    return true;
}


// Collect and validate player input

bool UI::getMove(const string& playerName, Position& from, Position& to) const{

    while(true){

        cout << playerName << ", enter your move (for example: b2 b3): ";

        string line;

        // Read the entire line of input

        if(!getline(cin, line)){
            return false;
        }

        // Remove extra whitespace and convert to lowercase

        line = toLower(trim(line));

        // Check if the player wants to quit

        if(line == "quit"){
            return false;
        }

        // Check if the player wants instructions

        if(line == "help"){
            showInstructions();
            continue;
        }

        // Parse the player's input

        stringstream ss(line);

        string start;
        string end;
        string extra;

        // Check if two squares were entered

        if(!(ss >> start >> end)){

            showError("Please enter two squares, like: b2 b3");
            continue;
        }

        // Check if additional input was entered

        if(ss >> extra){

            showError("Please enter only two squares.");
            continue;
        }

        // Check if the starting square is valid

        if(!parseSquare(start, from)){

            showError("Invalid starting square.");
            continue;
        }

        // Check if the ending square is valid

        if(!parseSquare(end, to)){

            showError("Invalid ending square.");
            continue;
        }

        return true;
    }
}
