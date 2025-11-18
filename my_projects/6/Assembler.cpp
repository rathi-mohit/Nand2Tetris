#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<string> files = {"Pong.asm", "Max.asm", "Rect.asm"};
    vector<string> wfiles = {"Pong.hack", "Max.hack", "Rect.hack"};
    for (int i = 0; i < 3; ++i) {
        ifstream file_1(files[i]);
        ofstream output(wfiles[i]);
        string command;

        unordered_map<string, long long> symbolTable = {
            {"R0", 0}, {"R1", 1}, {"R2", 2}, {"R3", 3},
            {"R4", 4}, {"R5", 5}, {"R6", 6}, {"R7", 7},
            {"R8", 8}, {"R9", 9}, {"R10", 10}, {"R11", 11},
            {"R12", 12}, {"R13", 13}, {"R14", 14}, {"R15", 15},
            {"SP", 0},
            {"LCL", 1},
            {"ARG", 2},
            {"THIS", 3},
            {"THAT", 4},
            {"SCREEN", 16384},
            {"KBD", 24576}
        };


        unordered_map<string, string> mnemonics = {
            {"0",   "0101010"},
            {"1",   "0111111"},
            {"-1",  "0111010"},
            {"D",   "0001100"},
            {"A",   "0110000"},
            {"M",   "1110000"},
            {"!D",  "0001101"},
            {"!A",  "0110001"},
            {"!M",  "1110001"},
            {"-D",  "0001111"},
            {"-A",  "0110011"},
            {"-M",  "1110011"},
            {"D+1", "0011111"},
            {"A+1", "0110111"},
            {"M+1", "1110111"},
            {"D-1", "0001110"},
            {"A-1", "0110010"},
            {"M-1", "1110010"},
            {"D+A", "0000010"},
            {"D+M", "1000010"},
            {"D-A", "0010011"},
            {"D-M", "1010011"},
            {"A-D", "0000111"},
            {"M-D", "1000111"},
            {"D&A", "0000000"},
            {"D&M", "1000000"},
            {"D|A", "0010101"},
            {"D|M", "1010101"}
        };


        unordered_map<string, string> jump_mnem = {
            {"JGT", "001"},
            {"JEQ", "010"},
            {"JGE", "011"},
            {"JLT", "100"},
            {"JNE", "101"},
            {"JLE", "110"},
            {"JMP", "111"}
        };

        int count = 0, ram_bar = 16;

        while (getline(file_1, command)) {
            if (command == "\n") continue;
            if (command.length() == 0) continue;

            if (command.length() > 1) {
                int start = 0;
                while (command[start] == ' ') ++start;

                if (command[start] == '/' && command[start + 1] == '/') {
                    continue;
                } 
                else if (command[start] == '(') {
                    symbolTable[command.substr(start + 1, command.length() - 2)] = count; --count;
                }
                ++count;
            }
        }

        ifstream file_3(files[i]);

         while (getline(file_3, command)) {
            if (command == "\n") continue;
            if (command.length() == 0) continue;

            if (command.length() > 1) {
                int start = 0;
                while (command[start] == ' ') ++start;

                if (command[start] == '/' && command[start + 1] == '/') {
                    continue;
                } 

                else if (command[start] == '@') {
                    if (command[start + 1] < '0' || command[start + 1] > '9') {
                        bool found = 0;
                        string key = command.substr(start + 1, command.length() - start - 1);
                        for (auto it = symbolTable.begin(); it != symbolTable.end(); ++it) {
                            if (it -> first == key) {
                                found = 1;
                                break;
                            }
                        }
                        if (!found) {
                            symbolTable[command.substr(start + 1, command.length() - 1)] = ram_bar;
                            ++ram_bar;
                        }
                    }
                }
            }
        }
        int c = 0;
        ifstream file_2(files[i]);
        while (getline(file_2, command)) {
            if (command == "\n") continue;
            if (command.length() == 0) continue;
            if (command.length() > 1) {
                int start = 0;
                while (command[start] == ' ') ++start;

                if (command[start] == '/' && command[start + 1] == '/') {
                    continue;
                } 
                if (command[start] == '(') continue;

                else if (command[start] == '@') {
                    output << 0;
                    long long dest;
                    if (command[start + 1] >= '0' && command[start + 1] <= '9')
                        dest = stoll(command.substr(start + 1, command.length() - start - 1));
                    else 
                        dest = symbolTable[command.substr(start + 1, command.length() - start - 1)];

                    vector<int> desti;
                    for (int i = 0; i < 15; ++i) {
                        desti.push_back((dest & 1));
                        dest = dest >> 1;
                    }
                    reverse(desti.begin(), desti.end());
                    for (auto it = desti.begin(); it != desti.end(); ++it) {
                        output << *it;
                    }
                    output << '\n';
                }
                else {
                    bool eq_flag = 0, sm_flag = 0;
                    int eq_ind = -1, sm_ind = -1;
                    for (int i = start; i < command.length(); ++i) {
                        if (command[i] == '=') {
                            eq_ind = i;
                            eq_flag = 1;
                            break;
                        }
                    }
                    for (int i = start; i < command.length(); ++i) {
                        if (command[i] == ';') {
                            sm_ind = i;
                            sm_flag = 1;
                            break;
                        }
                    }
                    if (eq_flag) {
                        output << "111";
                        string mnem = command.substr(eq_ind + 1, command.length() - eq_ind - 1);
                        output << mnemonics[mnem];

                        char d[3] = {'0', '0', '0'};
                        for (int i = start; i < eq_ind; ++i) {
                            if (command[i] == 'A') d[0] = '1';
                            if (command[i] == 'D') d[1] = '1';
                            if (command[i] == 'M') d[2] = '1';
                        }
                        output << d[0] << d[1] << d[2];
                        output << "000";
                        output << '\n';

                    }
                    else {
                        output << "111";
                        string dest = command.substr(start, sm_ind - start);
                        output << mnemonics[dest];
                        output << "000";
                        output << jump_mnem[command.substr(sm_ind + 1, 3)];
                        output << '\n';
                    }
                }
            }
        }
    }
}