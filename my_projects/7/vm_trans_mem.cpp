#include <bits/stdc++.h>
using namespace std;
int main(int argc, char *argv[]) {
    string inputFile = argv[1];

    ifstream file(inputFile);
    ofstream out(inputFile.substr(0, inputFile.find_last_of(".")) + ".asm");
    string command;
    int i = 0;
    unordered_map<string, string> seg = {
        {"local", "LCL"},
        {"this", "THIS"},
        {"that", "THAT"},
        {"argument", "ARG"}
    };
    while (getline(file, command)) {
        if (command.length() == 0 || command[0] == '/') continue;
        vector<string> vec;
        stringstream ss(command);
        string temp;
        while(getline(ss, temp, ' ')) {
            vec.push_back(temp);
        }
        if (vec.size() == 3) {
            if (vec[0] == "push") {
                if (vec[1] == "constant") {
                    out << "@" + vec[2] << '\n';
                    out << "D=A" << '\n';
                    out << "@SP" << '\n';
                    out << "A=M" << '\n';
                    out << "M=D" << '\n';
                    out << "@SP" << '\n';
                    out << "M=M+1" << '\n';
                }
                if (vec[1] == "static") {
                    out << "@16" << '\n';
                    out << "D=A" << '\n';
                    out << "@" + vec[2] << '\n';
                    out << "A=D+A" << '\n';
                    out << "D=M" << '\n';
                    out << "@SP" << '\n';
                    out << "A=M" << '\n';
                    out << "M=D" << '\n';
                    out << "@SP" << '\n';
                    out << "M=M+1" << '\n';
                }
                if (vec[1] == "local" || vec[1] == "this" || vec[1] == "that" || vec[1] == "argument") {
                    out << "@" << seg[vec[1]] << '\n';
                    out << "D=M" << '\n';
                    out << "@" + vec[2] << '\n';
                    out << "A=D+A" << '\n';
                    out << "D=M" << '\n';
                    out << "@SP" << '\n';
                    out << "A=M" << '\n';
                    out << "M=D" << '\n';
                    out << "@SP" << '\n';
                    out << "M=M+1" << '\n';
                }
                if (vec[1] == "temp") {
                    out << "@5" << '\n';
                    out << "D=A" << '\n';
                    out << "@" + vec[2] << '\n';
                    out << "A=D+A" << '\n';
                    out << "D=M" << '\n';
                    out << "@SP" << '\n';
                    out << "A=M" << '\n';
                    out << "M=D" << '\n';
                    out << "@SP" << '\n';
                    out << "M=M+1" << '\n';
                }
                if (vec[1] == "pointer") {
                    out << "@";
                    if (vec[2] == "0") out << "THIS" << '\n';
                    else out << "THAT" << '\n';
                    out << "D=M" << '\n';
                    out << "@SP" << '\n';
                    out << "A=M" << '\n';
                    out << "M=D" << '\n';
                    out << "@SP" << '\n';
                    out << "M=M+1" << '\n';
                }
            }
            if (vec[0] == "pop") {
                if (vec[1] == "local" || vec[1] == "this" || vec[1] == "that" || vec[1] == "argument") {
                    out << "@SP" << '\n';
                    out << "M=M-1" << '\n';
                    out << "@" << seg[vec[1]] << '\n';
                    out << "D=M" << '\n';
                    out << "@" + vec[2] << '\n';
                    out << "D=D+A" << '\n';
                    out << "@SP" << '\n';
                    out << "A=M" << '\n';
                    out << "A=M" << '\n';
                    out << "A=D+A" << '\n';
                    out << "D=A-D" << '\n';
                    out << "A=A-D" << '\n';
                    out << "M=D" << '\n';
                }
                if (vec[1] == "temp") {
                    out << "@5" << '\n';
                    out << "D=A" << '\n';
                    out << "@" + vec[2] << '\n';
                    out << "D=D+A" << '\n';
                    out << "@SP" << '\n';
                    out << "M=M-1" << '\n';
                    out << "A=M" << '\n';
                    out << "A=M" << '\n';
                    out << "A=D+A" << '\n';
                    out << "D=A-D" << '\n';
                    out << "A=A-D" << '\n';
                    out << "M=D" << '\n';
                }
                if (vec[1] == "static") {
                    out << "@16" << '\n';
                    out << "D=A" << '\n';
                    out << "@" + vec[2] << '\n';
                    out << "D=D+A" << '\n';
                    out << "@SP" << '\n';
                    out << "M=M-1" << '\n';
                    out << "A=M" << '\n';
                    out << "A=M" << '\n';
                    out << "A=D+A" << '\n';
                    out << "D=A-D" << '\n';
                    out << "A=A-D" << '\n';
                    out << "M=D" << '\n';
                }
                if (vec[1] == "pointer") {
                    out << "@";
                    if (vec[2] == "0") out << "THIS" << '\n';
                    else out << "THAT" << '\n';
                    out << "D=A" << '\n';
                    out << "@SP" << '\n';
                    out << "M=M-1" << '\n';
                    out << "A=M" << '\n';
                    out << "A=M" << '\n';
                    out << "A=D+A" << '\n';
                    out << "D=A-D" << '\n';
                    out << "A=A-D" << '\n';
                    out << "M=D" << '\n';
                }
            }
        }
        else {
            if (vec[0] == "add") {
                out << "@SP" << '\n';
                out << "M=M-1" << '\n';
                out << "A=M" << '\n';
                out << "D=M" << '\n';
                out << "@SP" << '\n';
                out << "M=M-1" << '\n';
                out << "A=M" << '\n';
                out << "M=M+D" << '\n';
                out << "@SP" << '\n';
                out << "M=M+1" << '\n';
            }
            if (vec[0] == "sub") {
                out << "@SP" << '\n';
                out << "M=M-1" << '\n';
                out << "A=M" << '\n';
                out << "D=M" << '\n';
                out << "@SP" << '\n';
                out << "M=M-1" << '\n';
                out << "A=M" << '\n';
                out << "M=M-D" << '\n';
                out << "@SP" << '\n';
                out << "M=M+1" << '\n';
            }
            if (vec[0] == "neg") {
                out << "@SP" << '\n';
                out << "M=M-1" << '\n';
                out << "A=M" << '\n';
                out << "M=-M" << '\n';
                out << "@SP" << '\n';
                out << "M=M+1" << '\n';
            }
            if (vec[0] == "and") {
                out << "@SP" << '\n';
                out << "M=M-1" << '\n';
                out << "A=M" << '\n';
                out << "D=M" << '\n';
                out << "@SP" << '\n';
                out << "M=M-1" << '\n';
                out << "A=M" << '\n';
                out << "M=M&D" << '\n';
                out << "@SP" << '\n';
                out << "M=M+1" << '\n';
            }
            if (vec[0] == "or") {
                out << "@SP" << '\n';
                out << "M=M-1" << '\n';
                out << "A=M" << '\n';
                out << "D=M" << '\n';
                out << "@SP" << '\n';
                out << "M=M-1" << '\n';
                out << "A=M" << '\n';
                out << "M=M|D" << '\n';
                out << "@SP" << '\n';
                out << "M=M+1" << '\n';
            }
            if (vec[0] == "not") {
                out << "@SP" << '\n';
                out << "M=M-1" << '\n';
                out << "A=M" << '\n';
                out << "D=!M" << '\n';
                out << "@SP" << '\n';
                out << "A=M" << '\n';
                out << "M=D" << '\n';
                out << "@SP" << '\n';
                out << "M=M+1" << '\n';
            }
            if (vec[0] == "eq") {
                out << "@SP" << '\n';
                out << "M=M-1" << '\n';
                out << "A=M" << '\n';
                out << "D=M" << '\n';
                out << "@SP" << '\n';
                out << "M=M-1" << '\n';
                out << "A=M" << '\n';
                out << "D=D-M" << '\n';
                out << "@EQ" << i << '\n';
                out << "D;JEQ" << '\n';
                out << "@NEQ" << i << '\n';
                out << "D;JNE" << '\n';

                out << "(EQ" << i << ")" << '\n';
                out << "@SP" << '\n';
                out << "A=M" << '\n';
                out << "M=-1" << '\n';
                out << "@SP" << '\n';
                out << "M=M+1" << '\n';
                out << "@END" << i << '\n';
                out << "D;JMP" << '\n';
                
                out << "(NEQ" << i << ")" << '\n';
                out << "@SP" << '\n';
                out << "A=M" << '\n';
                out << "M=0" << '\n';
                out << "@SP" << '\n';
                out << "M=M+1" << '\n';
                out << "@END" << i << '\n';
                out << "D;JMP" << '\n';
                out << "(END" << i << ")" << '\n';
                ++i;
            }
            if (vec[0] == "lt") {
                out << "@SP" << '\n';
                out << "M=M-1" << '\n';
                out << "A=M" << '\n';
                out << "D=M" << '\n';
                out << "@SP" << '\n';
                out << "M=M-1" << '\n';
                out << "A=M" << '\n';
                out << "D=M-D" << '\n';
                out << "@LT" << i << '\n';
                out << "D;JLT" << '\n';
                out << "@NLT" << i << '\n';
                out << "D;JGE" << '\n';
                
                out << "(LT" << i << ")" << '\n';
                out << "@SP" << '\n';
                out << "A=M" << '\n';
                out << "M=-1" << '\n';
                out << "@SP" << '\n';
                out << "M=M+1" << '\n';
                out << "@END" << i << '\n';
                out << "D;JMP" << '\n';
                
                out << "(NLT" << i << ")" << '\n';
                out << "@SP" << '\n';
                out << "A=M" << '\n';
                out << "M=0" << '\n';
                out << "@SP" << '\n';
                out << "M=M+1" << '\n';
                out << "@END" << i << '\n';
                out << "D;JMP" << '\n';
                out << "(END" << i << ")" << '\n';
                ++i;
            }
            if (vec[0] == "gt") {
                out << "@SP" << '\n';
                out << "M=M-1" << '\n';
                out << "A=M" << '\n';
                out << "D=M" << '\n';
                out << "@SP" << '\n';
                out << "M=M-1" << '\n';
                out << "A=M" << '\n';
                out << "D=M-D" << '\n';
                out << "@GT" << i << '\n';
                out << "D;JGT" << '\n';
                out << "@NGT" << i << '\n';
                out << "D;JLE" << '\n';
                
                
                out << "(GT" << i << ")" << '\n';
                out << "@SP" << '\n';
                out << "A=M" << '\n';
                out << "M=-1" << '\n';
                out << "@SP" << '\n';
                out << "M=M+1" << '\n';
                out << "@END" << i << '\n';
                out << "D;JMP" << '\n';
                // out << "@END" << '\n';
                // out << "D;JMP" << '\n';
                out << "(NGT" << i << ")" << '\n';
                out << "@SP" << '\n';
                out << "A=M" << '\n';
                out << "M=0" << '\n';
                out << "@SP" << '\n';
                out << "M=M+1" << '\n';
                out << "@END" << i << '\n';
                out << "D;JMP" << '\n';
                out << "(END" << i << ")" << '\n';
                // out << "@END" << '\n';
                // out << "D;JMP" << '\n';
                // 
                ++i;
            }
        }
    }
}