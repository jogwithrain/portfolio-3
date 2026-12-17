#include <iostream>
#include <cassert>
#include <vector>
#include <fstream>
#include <iomanip>

using namespace std;
class gameBoard {
private:
    string player;
    int money = 0;
    bool easy = true;
    bool medium = true;
    bool hard = true;
    int treasure = 0;
public:
    gameBoard() {
        player = "Unknown";
        money = 0;
    }
    gameBoard(string p) {
        player = p;
        money = 0;
    }
    string getName() {
        return player;
    }
    int getMoney() {
        return money;
    }
    void addMoney(int x) {
        money = money + x;
    }
    bool easy1() {
        return easy;
    }
    void modeasy(bool x) {
        easy = x;
    }
    bool meidum() {
        return medium;
    }
    void modmeidum(bool x) {
        medium = x;
    }
    bool hard1() {
        return hard;
    }
    void modhard(bool x) {
        hard = x;
    }
    void treasureCollected(int x) {
        treasure = treasure+ x;
    }
    int treasureCollected() {
        return treasure;
    }
    bool savePlayerData(const gameBoard& p, const string& filename = "player_save.txt") {
        ofstream file(filename);
        if (!file) {
            return false;
        }

        file << quoted(p.player) << endl;
        file << p.money << endl;
        file << p.easy << endl;
        file << p.medium << endl;
        file << p.hard << endl;
        file << p.treasure << endl;
        return static_cast<bool>(file);
    }
    bool loadPlayerData(gameBoard& p, const string& filename = "player_save.txt") {
        ifstream file(filename);
        if (!file) { //Checks if file open
            return false;
        }

        gameBoard loaded;
        if (!(file >> quoted(loaded.player)
            >> loaded.money
            >> loaded.easy
            >>loaded.medium
            >>loaded.hard
            >>loaded.treasure)) {
            return false;
        }

        p = loaded;
        return true;
    }
};
void camera(vector<vector<char>>& v, vector<vector<char>>& v2, bool& floor2, string input, int& pr, int& pc, int& o, vector<int>& total, vector<string>& name, int& lever,gameBoard& a);
void camera2(vector<vector<char>>& v, string input, int& pr, int& pc, int& o, int& omax, vector<int>& total, vector<string>& name, int& incCam, int& incStre,gameBoard& a);
bool easy(gameBoard& x);
bool medium(gameBoard& x);
bool hard(gameBoard& x);
bool game(gameBoard& x);
int main() {
    srand(time(0));
    string name;
    cout << "To Start Enter your Name:" << endl;
    cin >> name;
    gameBoard player1(name);
    bool start = true;
    while (start) {
        string input;
        cout << "Type play to start and quit to end. If you want to load in data type Load.Type save to save your data." << endl;
        cin >> input;
        if (input == "play" || input == "Play" || input == "PLAY") {
            game(player1);
        }
        else if (input == "Load" || input == "load" || input == "LOAD") {
            if (player1.loadPlayerData(player1)) {
                cout << "Player data is loaded in" << endl;
            }
            else {
                cout << "No valid player save was found." << endl;
            }
        }
        else if (input == "Save" || input == "save" || input == "SAVE") {
            if (player1.savePlayerData(player1)) {
                cout << "Player data saved." << endl;
            }
            else {
                cout << "Could not save player data." << endl;
            }
        }
        else if (input == "quit" || input == "QUIT" || input == "Quit") {
            start = false;
        }
        else if (input == "Stats" || input == "STATS" || input == "stats") {
            cout << "The current stats:" << endl;
            cout << player1.getMoney() << endl;
            cout << player1.treasureCollected() << endl;
        }
        else {
            cout << "Invaild response, please retry" << endl;
        }

    }
}


bool game(gameBoard& x) {
    bool easylvl=false;
    bool medlvl=false;
    if (x.easy1() == true) {
         easylvl = easy(x);
        if (easylvl == false ) {
            cout << x.getName() << " has failed the easy level. You will be brought to the main menu to restart from the beginning." << endl;
            return false;
        }
    }
    if (x.meidum() == true || easylvl == true) {
        cout << x.getName() << " has passed easy mode! You will proceed to the Medium level" << endl;
         medlvl = medium(x);
        if (medlvl == false) {
            cout << x.getName() << " has failed the medium level. You will be brought to the main menu to restart from the beginning." << endl;
            return false;
        }
    }
     if(x.hard1()==true || medlvl==true) {
            cout << x.getName() << " has passed medium mode! You will proceed to the Hard Level" << endl;
            bool hardlvl = hard(x);
            if (hardlvl == false) {
                cout << x.getName() << " has failed the medium level. You will be brought to the main menu to restart from the beginning." << endl;
                return false;
            }
            cout << "Congrats you passed them all. You will be brought to the main menu" << endl;
            return true;
        }
    }



bool easy(gameBoard& z) {
    cout << "You can move up, down, right, left, and inspect an item. You can't cross a wall or potential treasure" << endl;
    cout << "In order to pass Easy level, you need to collect 7 treasures. Good luck scientist!" << endl;
    int pr = 2; //tracks the @ rows
    int pc = 4; //tracks the @ column
    int totalEarnings = 0;
    gameBoard& a = z;
    int track = 0;
    vector<int> total = {};
    vector<string> treasures = {};
    int oxygen = 50;
    vector<vector<char>> v = {
        {' ', ' ', ' ', ' ',' ',' ',' ',' ',' ',' ',},
        {' ', ' ', ' ', ' ',' ',' ',' ',' ',' ',' ',},
        {'~', '~', '~', '~','@','~','~','~','~','~',},
        {' ', ' ', '*', ' ',' ',' ',' ',' ',' ',' ',},
        {'*', ' ', ' ', ' ',' ','*',' ','#',' ',' ',},
        {'#', ' ', ' ', '#',' ',' ',' ',' ','*','#',},
        {'#', ' ', ' ', ' ',' ',' ',' ','#','#','#',},
        {' ', ' ', '#', '*',' ','#','#','#','#','#',},
        {'*', '#', '#', '*','#','#','#','#','#','#',},
        {'#', '#', '#', '#','#','#','#','#','#','#',},
    };
    vector<vector<char>> v2 = {};
    for (int i = pr - 2;i < 5;i++) { //Displays the first box
        for (int j = pc - 2;j < 7;j++) {
            cout << v[i][j];
        }
        cout << endl;
    }
    bool success = false;
    while ((oxygen > 0) || (success == true)) {
        string x;
        cout << "Enter your move: " << endl;
        cin >> x;
        bool floor2 = false;
        int lever = 0;
        camera(v, v2, floor2, x, pr, pc, oxygen, total, treasures, lever,a);
        if (pr == 0 && floor2 == false) {
            if (track < treasures.size()) {
                int temp = 0;
                cout << "Treasures collected:" << endl;
                while (track < treasures.size()) {
                    cout << treasures.at(track) << ": $" << total.at(track) << endl;
                    temp = temp + total.at(track);
                    track++;
                }
                cout << "Total Earnings: $" << temp << endl;
            }
        }
        if (treasures.size() > 6) {
            success = true;
            int temp = 0;
            cout << "You've collected: " << endl;
            for (int i = 0;i < treasures.size();i++) {
                cout << treasures.at(i) << ": $" << total.at(i) << endl;
                temp = temp + total.at(i);
            }
            cout << "Total Revanue of: $" << temp << endl;
            z.addMoney(temp);
            cout << "Your money now is: $" << z.getMoney() << endl;
            z.modeasy(false);
            z.treasureCollected(6);
            return true;
        }
    }
    cout << "You failed!" << endl;
    return false;
}
bool medium(gameBoard& z) {
    cout << "You can move up, down, right, left, and inspect an item. You can't cross a wall or potential treasure" << endl;
    cout << "In order to pass Medium level, you need to collect 10 treasures. Good luck scientist!" << endl;
    int pr = 2; //tracks the @ rows
    int pc = 4; //tracks the @ column
    int totalEarnings = 0;
    gameBoard& a = z;
    int track = 0;
    int lever = 0;
    vector<int> total = {};
    vector<string> treasures = {};
    int oxygen = 50;
    bool floor2 = false;


    vector<vector<char>> v = {
        {' ', ' ', ' ', ' ',' ',' ',' ',' ',' ',' ',},
        {' ', ' ', ' ', ' ',' ',' ',' ',' ',' ',' ',},
        {'~', '~', '~', '~','@','~','~','~','~','~',},
        {' ', ' ', '*', ' ',' ',' ',' ',' ',' ',' ',},
        {'*', ' ', ' ', ' ',' ','*',' ','#',' ',' ',},
        {'#', ' ', ' ', '#',' ',' ',' ',' ','*','#',},
        {'#', ' ', ' ', ' ',' ',' ',' ','#','#','#',},
        {' ', ' ', '#', ' ',' ','#','#','#','#','#',},
        {'*', '#', '#', ' ','#','#','#','#','#','#',},
        {'#', '#', '#', ' ','#','#','#','#','#','#',},
    };
    vector<vector<char>> v2 = {
        {'#', '#', '#', ' ','#','#','#','#','#','#',},
        {'#', '#', '#', ' ','#','#','#','#','#','#',},
        {'#', ' ', '|', ' ',' ',' ','*','o','o','#',},
        {'#', '*', '#', ' ',' ',' ',' ','o','o','#',},
        {'#', '*', '#', '#','#','*',' ','#','o','#',},
        {'#', '#', '*', '#','/',' ',' ','#','#','#',},
        {'#', '#', ' ', ' ',' ',' ','*','#','#','#',},
        {'#', '#', '#', '/',' ','#','#','#','#','#',},
        {'#', '#', '#', '#','#','#','#','#','#','#',},
        {'#', '#', '#', '#','#','#','#','#','#','#',},
    };
    for (int i = pr - 2;i < 5;i++) { //Displays the first box
        for (int j = pc - 2;j < 7;j++) {
            cout << v[i][j];
        }
        cout << endl;
    }
    bool success = false;
    while ((oxygen > 0) || (success == true)) {
        string x;
        cout << "Enter your move: " << endl;
        cin >> x;
        camera(v, v2, floor2, x, pr, pc, oxygen, total, treasures, lever,a);
        if (pr == 0 && floor2 == false) {
            if (track < treasures.size()) {
                int temp = 0;
                cout << "Treasures collected:" << endl;
                while (track < treasures.size()) {
                    cout << treasures.at(track) << ": $" << total.at(track) << endl;
                    temp = temp + total.at(track);
                    track++;
                }
                cout << "Total Earnings: $" << temp << endl;
            }
        }
        if (treasures.size() > 10) {
            success = true;
            int temp = 0;
            cout << "You've collected: " << endl;
            for (int i = 0;i < treasures.size();i++) {
                cout << treasures.at(i) << ": $" << total.at(i) << endl;
                temp = temp + total.at(i);
            }
            cout << "Total Revanue of: $" << temp << endl;
            z.addMoney(temp);
            z.modmeidum(false);
            z.treasureCollected(10);
            cout << "Your money now is: $" << z.getMoney() << endl;
            return true;
        }
    }
    cout << "You failed!" << endl;
    return false;
}
bool hard(gameBoard& z) {
    cout << "You can move up, down, right, left, and inspect an item. You can't cross a wall or potential treasure" << endl;
    cout << "In order to pass Hard level, you need to collect 7 treasures. Good luck scientist!" << endl;
    gameBoard& a = z;
    int pr = 2; //tracks the @ rows
    int pc = 4; //tracks the @ column
    int totalEarnings = 0;
    int track = 0;
    vector<int> total = {};
    vector<string> treasures = {};
    vector<string> upgrade = { "Oxygen upgrade", "Increased Camera Range", "Increase Strength" };
    bool oxyUp = false;
    bool inCam = false;
    bool incStren = false;
    int oxygen = 50;
    int omax = 50;
    int incCam = 5;
    int incStre = 1;
    vector<vector<char>> v = {
        {' ', ' ', ' ', ' ',' ',' ',' ',' ',' ',' ',},
        {' ', ' ', ' ', ' ',' ',' ',' ',' ',' ',' ',},
        {'~', '~', '~', '~','@','~','~','~','~','~',},
        {'*', ' ', '*', ' ',' ',' ',' ',' ',' ',' ',},
        {'*', 'X', 'X', ' ',' ','*',' ','#',' ',' ',},
        {'#', ' ', ' ', '#','X','X',' ','X','*','#',},
        {'#', 'X', ' ', ' ',' ',' ',' ','#','#','#',},
        {' ', 'X', '#', '*',' ','#','#','#','#','#',},
        {'*', '#', '#', '*','#','#','#','#','#','#',},
        {'#', '#', '#', '#','#','#','#','#','#','#',},
    };
    for (int i = pr - 2;i < 5;i++) { //Displays the first box
        for (int j = pc - 2;j < 7;j++) {
            cout << v[i][j];
        }
        cout << endl;
    }
    bool success = false;
    while ((oxygen > 0) || (success == true)) {
        string x;
        cout << "Enter your move: " << endl;
        cin >> x;
        camera2(v, x, pr, pc, oxygen, omax, total, treasures, incCam, incStre,a);
        if (pr == 2) {
            if (track < treasures.size()) {
                int temp = 0;
                cout << "Treasures collected:" << endl;
                while (track < treasures.size()) {
                    cout << treasures.at(track) << ": $" << total.at(track) << endl;
                    temp = temp + total.at(track);
                    track++;
                }
                cout << "Total Earnings: $" << temp << endl;
            }
            cout << "Would you like to buy an upgrade? Type Yes for upgrade or click on any key to skip" << endl;
            string response;
            cin >> response;
            if (response == "YES" || response == "yes" || response == "Yes") {
                cout << "What would you like to purchase? 1,2,3 or none." << endl;
                cout << "Each upgrade costs $100." << endl;
                for (int i = 0; i < upgrade.size();i++) {
                    cout << upgrade[i] << endl;
                }
                cin >> response;
                if (response == "1") {
                    if (oxyUp == true) {
                        cout << "You've already purchased this" << endl;
                    }
                    else {
                        if (z.getMoney() >= 100) {
                            oxyUp = true;
                            upgrade[0] = "Brought";
                            z.addMoney(-100);
                            cout << "Upgrade added." << endl;
                            omax = 70;
                        }
                        else {
                            cout << "You don't have enough to purchase this" << endl;
                        }
                    }

                }
                else if (response == "2") {
                    if (inCam == true) {
                        cout << "You've already purchased this" << endl;
                    }
                    else {
                        if (z.getMoney() >= 100) {
                            inCam = true;
                            upgrade[1] = "Brought";
                            z.addMoney(-100);
                            incCam = 6;
                            cout << "Upgrade added." << endl;
                        }
                        else {
                            cout << "You don't have enough to purchase this" << endl;
                        }
                    }
                }
                else if (response == "3") {
                    if (incStren == true) {
                        cout << "You've already purchased this" << endl;
                    }
                    else {
                        if (z.getMoney() >= 100) {
                            incStren = true;
                            upgrade[2] = "Brought";
                            z.addMoney(-100);
                            incStre = 4;
                            cout << "Upgrade added." << endl;
                        }
                        else {
                            cout << "You don't have enough to purchase this" << endl;
                        }
                    }
                }
                else {
                    cout << "We will count that as no. You have not purchased anything. To reopen the shop. Re-enter the surface" << endl;
                }
            }
        }
        if (treasures.size() > 6) {
            success = true;
            int temp = 0;
            cout << "You've collected: " << endl;
            for (int i = 0;i < treasures.size();i++) {
                cout << treasures.at(i) << ": $" << total.at(i) << endl;
                temp = temp + total.at(i);
            }
            cout << "Total Revanue of: $" << temp << endl;
            z.addMoney(temp);
            cout << "Your money now is: $" << z.getMoney() << endl;
            z.modeasy(true);
            z.modmeidum(true);
            z.treasureCollected(6);
            return true;
        }
    }
    cout << "You failed!" << endl;
    return false;
}

void camera(vector<vector<char>>& v, vector<vector<char>>& v2, bool& floor2, string input, int& pr, int& pc, int& o, vector<int>& total, vector<string>& name, int& lever,gameBoard& a) {
    if (floor2 == false) {
        if (input == "w" || input == "W" || input == "Up" || input == "up") {
            if (pr > 2 && v[pr - 1][pc] != '#' && v[pr - 1][pc] != '*') {
                if (pr == 2) { v[pr][pc] = '~'; }
                else { v[pr][pc] = ' '; }
                pr--;
                v[pr][pc] = '@';
                int r = pr - 2;
                int c = pc - 2;
                if (pr == 2) { o = 50; }
                else { o = o - (rand() % (5 - 1) + 1); }
                if (r < 3) {
                    for (int i = r;i < r + 5 && (i < v.size());i++) {
                        for (int j = c; j < c + 5; j++) {
                            if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                                cout << v[i][j];
                            }
                            else {
                                cout << ' ';
                            }
                        }
                        cout << endl;
                    }
                    cout << o << "/50" << endl;
                }
                else {
                    for (int i = r;i < r + 5 && (i < v.size());i++) {
                        for (int j = c; j < c + 5; j++) {
                            if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                                cout << v[i][j];
                            }
                            else {
                                cout << ' ';
                            }
                        }
                        cout << endl;
                    }
                    cout << o << "/50" << endl;
                }
            }
            else {
                int r = pr - 2;
                int c = pc - 2;
                for (int i = r; i < r + 5 && (i < v.size());i++) {
                    for (int j = c; j < c + 5; j++) {
                        if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                            cout << v[i][j];
                        }
                        else {
                            cout << ' ';
                        }
                    }
                    cout << endl;
                }
                cout << "You can't cross over there, you lose no oxygen" << endl;
                cout << o << "/50" << endl;
            }
        }

        else if (input == "s" || input == "S" || input == "Down" || input == "down") {
            if (pr < 9 && (v[pr + 1][pc] != '#' && v[pr + 1][pc] != '*')) {
                if (pr == 2) { v[pr][pc] = '~'; }
                else { v[pr][pc] = ' '; }
                pr++;
                v[pr][pc] = '@';
                int r = pr - 2;
                int c = pc - 2;
                if (pr == 2) { o = 50; }
                else { o = o - (rand() % (5 - 1) + 1); }
                if (r > 5) {
                    for (int i = r;i < v.size();i++) {
                        for (int j = c; j < c + 5; j++) {
                            if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                                cout << v[i][j];
                            }
                            else {
                                cout << ' ';
                            }
                        }
                        cout << endl;
                    }
                    cout << o << "/50" << endl;
                }
                else {
                    for (int i = r;i < r + 5 && (i < v.size());i++) {
                        for (int j = c; j < c + 5; j++) {
                            if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                                cout << v[i][j];
                            }
                            else {
                                cout << ' ';
                            }
                        }
                        cout << endl;
                    }
                    cout << o << "/50" << endl;
                }
            }
            else if (pr == 9) {
                v2[pr][pc] = ' ';
                pr = 0;
                pc = 3;
                int r = pr - 2;
                int c = pc - 2;
                v2[pr][pc] = '@';
                floor2 = true;
                cout << "You've enetered the secert hole" << endl;
                for (int i = 0;i < 3;i++) {
                    for (int j = 1;j < 6;j++) {
                        cout << v2[i][j];
                    }
                    cout << endl;
                }
            }
            else {
                int r = pr - 2;
                int c = pc - 2;
                for (int i = r; i < r + 5 && (i < v.size());i++) {
                    for (int j = c; j < c + 5; j++) {
                        if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                            cout << v[i][j];
                        }
                        else {
                            cout << ' ';
                        }
                    }
                    cout << endl;
                }
                cout << "You can't cross over there, you lose no oxygen" << endl;
                cout << o << "/50" << endl;
            }

        }
        else if (input == "d" || input == "D" || input == "Right" || input == "right") {
            if (pc < 9 && v[pr][pc + 1] != '#' && v[pr][pc + 1] != '*') {
                if (pr == 2) { v[pr][pc] = '~'; }
                else { v[pr][pc] = ' '; }
                pc++;
                v[pr][pc] = '@';
                int r = pr - 2;
                int c = pc - 2;
                if (pr == 2) { o = 50; }
                else { o = o - (rand() % (5 - 1) + 1); }
                if (c > 5) {
                    for (int i = r;i < r + 5 && (i < v.size());i++) {
                        for (int j = c; j < c + 5; j++) {
                            if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                                cout << v[i][j];
                            }
                            else {
                                cout << ' ';
                            }
                        }
                        cout << endl;
                    }
                    cout << o << "/50" << endl;
                }
                else {
                    for (int i = r;i < r + 5 && (i < v.size());i++) {
                        for (int j = c; j < c + 5; j++) {
                            if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                                cout << v[i][j];
                            }
                            else {
                                cout << ' ';
                            }
                        }
                        cout << endl;
                    }
                    cout << o << "/50" << endl;
                }
            }
            else {
                int r = pr - 2;
                int c = pc - 2;
                for (int i = r;i < r + 5 && (i < v.size());i++) {
                    for (int j = c;j < c + 5 && (j < v[i].size());j++) {
                        cout << v[i][j];
                    }
                    cout << endl;
                }
                cout << "You can't cross over there, you lose no oxygen" << endl;
                cout << o << "/50" << endl;
            }
        }
        else if (input == "a" || input == "A" || input == "Left" || input == "left") {
            if (pc > 0 && v[pr][pc - 1] != '#' && (v[pr][pc - 1] != '*')) {
                if (pr == 2) { v[pr][pc] = '~'; }
                else { v[pr][pc] = ' '; }
                pc--;
                v[pr][pc] = '@';
                int r = pr - 2;
                int c = pc - 2;
                if (pr == 2) { o = 50; }
                else { o = o - (rand() % (5 - 1) + 1); }
                if (c < 0) { // Bound check
                    for (int i = r;i < r + 5 && (i < v.size());i++) {
                        for (int j = c; j < c + 5; j++) {
                            if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                                cout << v[i][j];
                            }
                            else {
                                cout << ' ';
                            }
                        }
                        cout << endl;
                    }
                    cout << o << "/50" << endl;
                }
                else {
                    for (int i = r;i < r + 5 && (i < v.size());i++) {
                        for (int j = c; j < c + 5; j++) {
                            if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                                cout << v[i][j];
                            }
                            else {
                                cout << ' ';
                            }
                        }
                        cout << endl;
                    }
                    cout << o << "/50" << endl;
                }
            }
            else {
                int r = pr - 2;
                int c = pc - 2;
                for (int i = r;i < r + 5 && (i < v.size());i++) {
                    for (int j = c; j < c + 5; j++) {
                        if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                            cout << v[i][j];
                        }
                        else {
                            cout << ' ';
                        }
                    }
                    cout << endl;
                }
                cout << "You can't cross over there, you lose no oxygen" << endl;
                cout << o << "/50" << endl;
            }
        }
        else if (input == "inspect" || input == "Inspect") {
            if ((pr > 0 && v[pr - 1][pc] == '*') || (pr < 9 && v[pr + 1][pc] == '*') || (pc < 9 && v[pr][pc + 1] == '*') || (pc > 0 && v[pr][pc - 1] == '*')) {
                vector<string> treasure = { "Boot","Coin","Crab","Echo Shard","Golden Shark-tooth","Pearls","Bronze Sword", "Phantom membrane", "Slime", "Magic Wand", "JBL Speaker" };
                vector<int> value = { 3,5,1,45,80,100,25,45,2,20,50 };
                int x = rand() % 11; //goes from 0 to 10
                name.push_back(treasure.at(x));
                total.push_back(value.at(x));
                cout << "You found treasure! You specifically found: " << treasure.at(x) << " worth $" << value.at(x) << endl;
                if ((pr > 0 && v[pr - 1][pc] == '*')) {
                    v[pr - 1][pc] = ' ';
                }
                if ((pr < 9 && v[pr + 1][pc] == '*')) {
                    v[pr + 1][pc] = ' ';
                }
                if ((pc < 9 && v[pr][pc + 1] == '*')) {
                    v[pr][pc + 1] = ' ';
                }
                if ((pc > 0 && v[pr][pc - 1] == '*')) {
                    v[pr][pc - 1] = ' ';
                }
            }
        }
        else if (input == "Save" || input == "save" || input == "SAVE") {
            if (a.savePlayerData(a)) {
                cout << "Player data saved." << endl;
            }
            else {
                cout << "Could not save player data." << endl;
            }
    }
    }
    else { //Floor 2 camera
        if (input == "w" || input == "W" || input == "Up" || input == "up") {
            if (pr == 0 && pc == 3) {
                v2[pr][pc] = ' ';
                pr = 9;
                pc = 3;
                floor2 = false;
                cout << "You've exited the secert hole" << endl;
                for (int i = 8;i < 10;i++) {
                    for (int j = 1;j < 6;j++) {
                        cout << v[i][j];
                    }
                    cout << endl;

                }
                v[pr][pc] = '@';
            }
            else if (pr == 1 && pc == 3) {
                v2[pr][pc] = ' ';
                pr--;
                v2[pr][pc] = '@';
                for (int i = 0;i < 2;i++) {
                    for (int j = 1;j < 6;j++) {
                        cout << v2[i][j];
                    }
                    cout << endl;
                }
                o = o - (rand() % (5 - 1) + 1);
                cout << o << "/50" << endl;
            }
            else if (pr == 2 && pc == 3) {
                v2[pr][pc] = ' ';
                pr--;
                v2[pr][pc] = '@';
                for (int i = 0;i < 3;i++) {
                    for (int j = 1;j < 6;j++) {
                        cout << v2[i][j];
                    }
                    cout << endl;
                }
                o = o - (rand() % (5 - 1) + 1);
                cout << o << "/50" << endl;
            }
            else if (pr > 0 && v2[pr - 1][pc] != '#' && v2[pr - 1][pc] != '*' && v2[pr - 1][pc] != '/' && v2[pr - 1][pc] != '|') {
                if (pc == 7 || pc == 8) { v2[pr][pc] = 'o'; }
                else { v2[pr][pc] = ' '; }
                pr--;
                v2[pr][pc] = '@';
                int r = pr - 2;
                int c = pc - 2;
                if (pc == 7 || pc == 8) { o = 50; }
                else {
                    o = o - (rand() % (5 - 1) + 1);
                }
                if (r < 3) {
                    for (int i = r;i < r + 5 && (i < v2.size());i++) {
                        for (int j = c; j < c + 5; j++) {
                            if (i >= 0 && i < v2.size() && j >= 0 && j < v2[i].size()) {
                                cout << v2[i][j];
                            }
                            else {
                                cout << ' ';
                            }
                        }
                        cout << endl;
                    }
                    cout << o << "/50" << endl;
                }

                else {
                    for (int i = r;i < r + 5 && (i < v2.size());i++) {
                        for (int j = c; j < c + 5; j++) {
                            if (i >= 0 && i < v2.size() && j >= 0 && j < v[i].size()) {
                                cout << v2[i][j];
                            }
                            else {
                                cout << ' ';
                            }
                        }
                        cout << endl;
                    }
                    cout << o << "/50" << endl;
                }
            }
            else {
                int r = pr - 2;
                int c = pc - 2;
                for (int i = r; i < r + 5 && (i < v2.size());i++) {
                    for (int j = c; j < c + 5; j++) {
                        if (i >= 0 && i < v2.size() && j >= 0 && j < v2[i].size()) {
                            cout << v2[i][j];
                        }
                        else {
                            cout << ' ';
                        }
                    }
                    cout << endl;
                }
                cout << "You can't cross over there, you lose no oxygen" << endl;
                cout << o << "/50" << endl;
            }
        }

        else if (input == "s" || input == "S" || input == "Down" || input == "down") {
            if (pr < 9 && (v2[pr + 1][pc] != '#' && v2[pr + 1][pc] != '*' && v2[pr + 1][pc] != '/' && v2[pr + 1][pc] != '|')) {
                if (pc == 7 || pc == 8) { v2[pr][pc] = 'o'; }
                else { v2[pr][pc] = ' '; }
                pr++;
                v2[pr][pc] = '@';
                int r = pr - 2;
                int c = pc - 2;
                if (pc == 7 || pc == 8) { o = 50; }
                else { o = o - (rand() % (5 - 1) + 1); }
                if (r > 5) {
                    for (int i = r;i < v2.size();i++) {
                        for (int j = c; j < c + 5; j++) {
                            if (i >= 0 && i < v2.size() && j >= 0 && j < v2[i].size()) {
                                cout << v2[i][j];
                            }
                            else {
                                cout << ' ';
                            }
                        }
                        cout << endl;
                    }
                    cout << o << "/50" << endl;
                }
                else if (r < 0) {
                    for (int i = 0;i < r + 5;i++) {
                        for (int j = c; j < c + 5; j++) {
                            if (i >= 0 && i < v2.size() && j >= 0 && j < v2[i].size()) {
                                cout << v2[i][j];
                            }
                            else {
                                cout << ' ';
                            }
                        }
                        cout << endl;
                    }
                    cout << o << "/50" << endl;
                }
                else {
                    for (int i = r;i < r + 5 && (i < v2.size());i++) {
                        for (int j = c; j < c + 5; j++) {
                            if (i >= 0 && i < v2.size() && j >= 0 && j < v2[i].size()) {
                                cout << v2[i][j];
                            }
                            else {
                                cout << ' ';
                            }
                        }
                        cout << endl;
                    }
                    cout << o << "/50" << endl;
                }
            }
            else {
                int r = pr - 2;
                int c = pc - 2;
                for (int i = r; i < r + 5 && (i < v2.size());i++) {
                    for (int j = c; j < c + 5; j++) {
                        if (i >= 0 && i < v2.size() && j >= 0 && j < v2[i].size()) {
                            cout << v2[i][j];
                        }
                        else {
                            cout << ' ';
                        }
                    }
                    cout << endl;
                }
                cout << "You can't cross over there, you lose no oxygen" << endl;
                cout << o << "/50" << endl;
            }

        }
        else if (input == "d" || input == "D" || input == "Right" || input == "right") {
            if (pc < 9 && v2[pr][pc + 1] != '#' && v2[pr][pc + 1] != '*' && v2[pr][pc + 1] != '/' && v2[pr][pc + 1] != '|') {
                if (pc == 7 || pc == 8) { v2[pr][pc] = 'o'; }
                else { v2[pr][pc] = ' '; }
                pc++;
                v2[pr][pc] = '@';
                int r = pr - 2;
                int c = pc - 2;
                if (pc == 7 || pc == 8) { o = 50; }
                else { o = o - (rand() % (5 - 1) + 1); }
                if (c > 5) {
                    for (int i = r;i < r + 5 && (i < v2.size());i++) {
                        for (int j = c; j < c + 5; j++) {
                            if (i >= 0 && i < v2.size() && j >= 0 && j < v2[i].size()) {
                                cout << v2[i][j];
                            }
                            else {
                                cout << ' ';
                            }
                        }
                    }
                    cout << o << "/50" << endl;
                }
                else {
                    for (int i = r;i < r + 5;i++) {
                        for (int j = c; j < c + 5; j++) {
                            if (i >= 0 && i < v2.size() && j >= 0 && j < v2[i].size()) {
                                cout << v2[i][j];
                            }
                            else {
                                cout << ' ';
                            }
                        }
                        cout << endl;
                    }
                    cout << o << "/50" << endl;
                }
            }
            else {
                int r = pr - 2;
                int c = pc - 2;
                for (int i = r;i < r + 5 && (i < v2.size());i++) {
                    for (int j = c; j < c + 5; j++) {
                        if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                            cout << v[i][j];
                        }
                        else {
                            cout << ' ';
                        }
                    }
                    cout << endl;
                }
                cout << "You can't cross over there, you lose no oxygen" << endl;
                cout << o << "/50" << endl;
            }
        }
        else if (input == "a" || input == "A" || input == "Left" || input == "left") {
            if (pc > 0 && (v2[pr][pc - 1] != '#') && (v2[pr][pc - 1] != '*') && v2[pr][pc - 1] != '/' && v2[pr][pc - 1] != '|') {
                if (pc == 7 || pc == 8) { v2[pr][pc] = 'o'; }
                else { v2[pr][pc] = ' '; }
                pc--;
                v2[pr][pc] = '@';
                int r = pr - 2;
                int c = pc - 2;
                if (pc == 7 || pc == 8) { o = 50; }
                else {
                    o = o - (rand() % (5 - 1) + 1);
                }
                if (c < 0) { // Bound check
                    for (int i = r;i < r + 5 && (i < v2.size());i++) {
                        for (int j = c; j < c + 5; j++) {
                            if (i >= 0 && i < v2.size() && j >= 0 && j < v2[i].size()) {
                                cout << v2[i][j];
                            }
                            else {
                                cout << ' ';
                            }
                        }
                        cout << endl;
                    }
                    cout << o << "/50" << endl;
                }
                else {
                    for (int i = r;i < r + 5 && (i < v2.size());i++) {
                        for (int j = c; j < c + 5; j++) {
                            if (i >= 0 && i < v2.size() && j >= 0 && j < v2[i].size()) {
                                cout << v2[i][j];
                            }
                            else {
                                cout << ' ';
                            }
                        }
                        cout << endl;
                    }
                    cout << o << "/50" << endl;
                }
            }
            else {
                int r = pr - 2;
                int c = pc - 2;
                for (int i = r;i < r + 5 && (i < v2.size());i++) {
                    for (int j = c; j < c + 5; j++) {
                        if (i >= 0 && i < v2.size() && j >= 0 && j < v2[i].size()) {
                            cout << v2[i][j];
                        }
                        else {
                            cout << ' ';
                        }
                    }
                    cout << endl;
                }
                cout << "You can't cross over there, you lose no oxygen" << endl;
                cout << o << "/50" << endl;
            }
        }
        else if (input == "inspect" || input == "Inspect") {
            if ((pr > 0 && v2[pr - 1][pc] == '*') || (pr < 9 && v2[pr + 1][pc] == '*') || (pc < 9 && v2[pr][pc + 1] == '*') || (pc > 0 && v2[pr][pc - 1] == '*')) {
                vector<string> treasure = { "Boot","Coin","Crab","Echo Shard","Golden Shark-tooth","Pearls","Bronze Sword", "Phantom membrane", "Slime", "Magic Wand", "JBL Speaker" };
                vector<int> value = { 3,5,1,45,80,100,25,45,2,20,50 };
                int x = rand() % 11; //goes from 0 to 10
                name.push_back(treasure.at(x));
                total.push_back(value.at(x));
                cout << "You found treasure! You specifically found: " << treasure.at(x) << " worth $" << value.at(x) << endl;
                if ((pr > 0 && v2[pr - 1][pc] == '*')) {
                    v2[pr - 1][pc] = ' ';
                }
                if ((pr < 9 && v2[pr + 1][pc] == '*')) {
                    v2[pr + 1][pc] = ' ';
                }
                if ((pc < 9 && v2[pr][pc + 1] == '*')) {
                    v2[pr][pc + 1] = ' ';
                }
                if ((pc > 0 && v2[pr][pc - 1] == '*')) {
                    v2[pr][pc - 1] = ' ';
                }
            }
            else if ((pc > 0 && v2[pr][pc - 1] == '|')) {
                cout << "You notice a door that's locked. Look for something to open it" << endl;
            }
            else if ((pr > 0 && v2[pr - 1][pc] == '/') || (pr < 9 && v2[pr + 1][pc] == '/') || (pc < 9 && v2[pr][pc + 1] == '/') || (pc > 0 && v2[pr][pc - 1] == '/')) {
                cout << "You've found a lever and moved it." << endl;
                lever++;
                if ((pr > 0 && v2[pr - 1][pc] == '/')) {
                    v2[pr - 1][pc] = '\\';
                }
                if ((pr < 9 && v2[pr + 1][pc] == '/')) {
                    v2[pr + 1][pc] = '\\';
                }
                if ((pc < 9 && v2[pr][pc + 1] == '/')) {
                    v2[pr][pc + 1] = '\\';
                }
                if ((pc > 0 && v2[pr][pc - 1] == '/')) {
                    v2[pr][pc - 1] = '\\';
                }
                if (lever != 2) {
                    cout << "Hmm, nothing happened" << endl;
                }
                else {
                    v2[2][2] = ' ';
                    cout << "You heard something open up." << endl;
                    cout << "Located at Floor 2 [2][2]" << endl;
                }
            }
            else if ((pr > 0 && v2[pr - 1][pc] == '\\') || (pr < 9 && v2[pr + 1][pc] == '\\') || (pc < 9 && v2[pr][pc + 1] == '\\') || (pc > 0 && v2[pr][pc - 1] == '\\')) {
                cout << "You've found a lever and moved it." << endl;
                lever--;
                if ((pr > 0 && v2[pr - 1][pc] == '\\')) {
                    v2[pr - 1][pc] = '/';
                }
                if ((pr < 9 && v2[pr + 1][pc] == '\\')) {
                    v2[pr + 1][pc] = '/';
                }
                if ((pc < 9 && v2[pr][pc + 1] == '\\')) {
                    v2[pr][pc + 1] = '/';
                }
                if ((pc > 0 && v2[pr][pc - 1] == '\\')) {
                    v2[pr][pc - 1] = '/';
                }
                if (lever != 2) {
                    cout << "Hmm, nothing happened" << endl;
                    v2[2][2] = '|';
                }
            }
            else {
                cout << "Look kid- you are only inspecting the ocean." << endl;
            }
        }
        else if (input == "Save" || input == "save" || input == "SAVE") {
            if (a.savePlayerData(a)) {
                cout << "Player data saved." << endl;
            }
            else {
                cout << "Could not save player data." << endl;
            }
    }
    }
}

void camera2(vector<vector<char>>& v, string input, int& pr, int& pc, int& o, int& omax, vector<int>& total, vector<string>& name, int& incCam, int& incStre,gameBoard& a) {
    if (input == "w" || input == "W" || input == "Up" || input == "up") {
        if (pr > 2 && v[pr - 1][pc] != '#' && v[pr - 1][pc] != '*' && v[pr - 1][pc] != 'X') {
            if (pr == 2) { v[pr][pc] = '~'; }
            else { v[pr][pc] = ' '; }
            pr--;
            v[pr][pc] = '@';
            int r = pr - 2;
            int c = pc - 2;
            if (pr == 2) { o = omax; }
            else { o = o - (rand() % (5 - 1) + 1); }
            if (r < 3) {
                for (int i = r;i < r + incCam && (i < v.size());i++) {
                    for (int j = c; j < c + incCam; j++) {
                        if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                            cout << v[i][j];
                        }
                        else {
                            cout << ' ';
                        }
                    }
                    cout << endl;
                }
                cout << o << "/" << omax << endl;
            }
            else {
                for (int i = r;i < r + incCam && (i < v.size());i++) {
                    for (int j = c; j < c + incCam; j++) {
                        if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                            cout << v[i][j];
                        }
                        else {
                            cout << ' ';
                        }
                    }
                    cout << endl;
                }
                cout << o << "/" << omax << endl;
            }
        }
        else {
            int r = pr - 2;
            int c = pc - 2;
            for (int i = r; i < r + incCam && (i < v.size());i++) {
                for (int j = c; j < c + incCam; j++) {
                    if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                        cout << v[i][j];
                    }
                    else {
                        cout << ' ';
                    }
                }
                cout << endl;
            }
            cout << "You can't cross over there, you lose no oxygen" << endl;
            cout << o << "/" << omax << endl;
        }
    }

    else if (input == "s" || input == "S" || input == "Down" || input == "down") {
        if (pr < 9 && (v[pr + 1][pc] != '#' && v[pr + 1][pc] != '*' && v[pr + 1][pc] != 'X')) {
            if (pr == 2) { v[pr][pc] = '~'; }
            else { v[pr][pc] = ' '; }
            pr++;
            v[pr][pc] = '@';
            int r = pr - 2;
            int c = pc - 2;
            if (pr == 2) { o = omax; }
            else { o = o - (rand() % (5 - 1) + 1); }
            if (r > 5) {
                for (int i = r;i < v.size();i++) {
                    for (int j = c; j < c + incCam; j++) {
                        if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                            cout << v[i][j];
                        }
                        else {
                            cout << ' ';
                        }
                    }
                    cout << endl;
                }
                cout << o << "/" << omax << endl;
            }
            else {
                for (int i = r;i < r + incCam && (i < v.size());i++) {
                    for (int j = c; j < c + incCam; j++) {
                        if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                            cout << v[i][j];
                        }
                        else {
                            cout << ' ';
                        }
                    }
                    cout << endl;
                }
                cout << o << "/" << omax << endl;
            }
        }
        else {
            int r = pr - 2;
            int c = pc - 2;
            for (int i = r; i < r + incCam && (i < v.size());i++) {
                for (int j = c; j < c + incCam; j++) {
                    if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                        cout << v[i][j];
                    }
                    else {
                        cout << ' ';
                    }
                }
                cout << endl;
            }
            cout << "You can't cross over there, you lose no oxygen" << endl;
            cout << o << "/" << omax << endl;
        }

    }
    else if (input == "d" || input == "D" || input == "Right" || input == "right") {
        if (pc < 9 && v[pr][pc + 1] != '#' && v[pr][pc + 1] != '*' && v[pr][pc + 1] != 'X') {
            if (pr == 2) { v[pr][pc] = '~'; }
            else { v[pr][pc] = ' '; }
            pc++;
            v[pr][pc] = '@';
            int r = pr - 2;
            int c = pc - 2;
            if (pr == 2) { o = omax; }
            else { o = o - (rand() % (5 - 1) + 1); }
            if (c > 5) {
                for (int i = r;i < r + incCam && (i < v.size());i++) {
                    for (int j = c; j < c + incCam; j++) {
                        if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                            cout << v[i][j];
                        }
                        else {
                            cout << ' ';
                        }
                    }
                    cout << endl;
                }
                cout << o << "/" << omax << endl;
            }
            else {
                for (int i = r;i < r + incCam && (i < v.size());i++) {
                    for (int j = c; j < c + incCam; j++) {
                        if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                            cout << v[i][j];
                        }
                        else {
                            cout << ' ';
                        }
                    }
                    cout << endl;
                }
                cout << o << "/" << omax << endl;
            }
        }
        else {
            int r = pr - 2;
            int c = pc - 2;
            for (int i = r;i < r + incCam && (i < v.size());i++) {
                for (int j = c;j < c + incCam && (j < v[i].size());j++) {
                    cout << v[i][j];
                }
                cout << endl;
            }
            cout << "You can't cross over there, you lose no oxygen" << endl;
            cout << o << "/" << omax << endl;
        }
    }
    else if (input == "a" || input == "A" || input == "Left" || input == "left") {
        if (pc > 0 && v[pr][pc - 1] != '#' && (v[pr][pc - 1] != '*') && v[pr][pc - 1] != 'X') {
            if (pr == 2) { v[pr][pc] = '~'; }
            else { v[pr][pc] = ' '; }
            pc--;
            v[pr][pc] = '@';
            int r = pr - 2;
            int c = pc - 2;
            if (pr == 2) { o = omax; }
            else { o = o - (rand() % (5 - 1) + 1); }
            if (c < 0) { // Bound check
                for (int i = r;i < r + incCam && (i < v.size());i++) {
                    for (int j = c; j < c + incCam; j++) {
                        if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                            cout << v[i][j];
                        }
                        else {
                            cout << ' ';
                        }
                    }
                    cout << endl;
                }
                cout << o << "/" << omax << endl;
            }
            else {
                for (int i = r;i < r + incCam && (i < v.size());i++) {
                    for (int j = c; j < c + incCam; j++) {
                        if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                            cout << v[i][j];
                        }
                        else {
                            cout << ' ';
                        }
                    }
                    cout << endl;
                }
                cout << o << "/" << omax << endl;
            }
        }
        else {
            int r = pr - 2;
            int c = pc - 2;
            for (int i = r;i < r + incCam && (i < v.size());i++) {
                for (int j = c; j < c + incCam; j++) {
                    if (i >= 0 && i < v.size() && j >= 0 && j < v[i].size()) {
                        cout << v[i][j];
                    }
                    else {
                        cout << ' ';
                    }
                }
                cout << endl;
            }
            cout << "You can't cross over there, you lose no oxygen" << endl;
            cout << o << "/" << omax << endl;
        }
    }
    else if (input == "inspect" || input == "Inspect") {
        if ((pr > 0 && v[pr - 1][pc] == '*') || (pr < 9 && v[pr + 1][pc] == '*') || (pc < 9 && v[pr][pc + 1] == '*') || (pc > 0 && v[pr][pc - 1] == '*')) {
            vector<string> treasure = { "Boot","Coin","Crab","Echo Shard","Golden Shark-tooth","Pearls","Bronze Sword", "Phantom membrane", "Slime", "Magic Wand", "JBL Speaker" };
            vector<int> value = { 3,5,1,45,80,100,25,45,2,20,50 };
            int x = rand() % 11; //goes from 0 to 10
            name.push_back(treasure.at(x));
            total.push_back(value.at(x));
            cout << "You found treasure! You specifically found: " << treasure.at(x) << " worth $" << value.at(x) << endl;
            if ((pr > 0 && v[pr - 1][pc] == '*')) {
                v[pr - 1][pc] = ' ';
            }
            if ((pr < 9 && v[pr + 1][pc] == '*')) {
                v[pr + 1][pc] = ' ';
            }
            if ((pc < 9 && v[pr][pc + 1] == '*')) {
                v[pr][pc + 1] = ' ';
            }
            if ((pc > 0 && v[pr][pc - 1] == '*')) {
                v[pr][pc - 1] = ' ';
            }
        }
        if ((pr > 0 && v[pr - 1][pc] == 'X') || (pr < 9 && v[pr + 1][pc] == 'X') || (pc < 9 && v[pr][pc + 1] == 'X') || (pc > 0 && v[pr][pc - 1] == 'X')) {
            cout << "This wall has a durability of 3" << endl;
            cout << "You can use 'break' to break the wall." << endl;
        }
    }
    else if (input == "break" || input == "Break") {
        if ((pr > 0 && v[pr - 1][pc] == 'X') || (pr < 9 && v[pr + 1][pc] == 'X') || (pc < 9 && v[pr][pc + 1] == 'X') || (pc > 0 && v[pr][pc - 1] == 'X'))
            if (incStre > 3) {
                if ((pr > 0 && v[pr - 1][pc] == 'X')) {
                    v[pr - 1][pc] = ' ';
                }
                if ((pr < 9 && v[pr + 1][pc] == 'X')) {
                    v[pr + 1][pc] = ' ';
                }
                if ((pc < 9 && v[pr][pc + 1] == 'X')) {
                    v[pr][pc + 1] = ' ';
                }
                if ((pc > 0 && v[pr][pc - 1] == 'X')) {
                    v[pr][pc - 1] = ' ';
                }
                cout << "You have enough to break the Wall." << endl;
            }
            else {
                cout << "You don't have enough strength to break that." << endl;
            }
    }
    else if (input == "Save" || input =="save" || input=="SAVE") {
        if (a.savePlayerData(a)) {
            cout << "Player data saved." << endl;
        }
        else {
            cout << "Could not save player data." << endl;
        }
    }
}