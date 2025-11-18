#include <bits/stdc++.h>
using namespace std;

int i_arith = 0; 
int i_func = 1;
unordered_map<string, string> seg = {
    {"local", "LCL"},
    {"this", "THIS"},
    {"that", "THAT"},
    {"argument", "ARG"}
};


string strip(string s) {
    int i = 0;
    for (i = 0; i < s.length(); ++i) {
        if (s[i] != ' ' && s[i] != '\t') {
            break;
        }
    }
    return s.substr(i, s.length() - i);
}

void arithmetic(vector<string> &vec, size_t start, ofstream &out) {
    if (vec[start] == "add") {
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
    if (vec[start] == "sub") {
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
    if (vec[start] == "neg") {
        out << "@SP" << '\n';
        out << "A=M-1" << '\n';
        out << "M=-M" << '\n';
    }
    if (vec[start] == "and") {
        out << "@SP" << '\n';
        out << "M=M-1" << '\n';
        out << "A=M" << '\n';
        out << "D=M" << '\n';
        out << "@SP" << '\n';
        out << "A=M-1" << '\n';
        out << "M=M&D" << '\n';
    }
    if (vec[start] == "or") {
        out << "@SP" << '\n';
        out << "M=M-1" << '\n';
        out << "A=M" << '\n';
        out << "D=M" << '\n';
        out << "@SP" << '\n';
        out << "A=M-1" << '\n';
        out << "M=M|D" << '\n';
    }
    if (vec[start] == "not") {
        out << "@SP" << '\n';
        out << "A=M-1" << '\n';
        out << "M=!M" << '\n';
    }
    if (vec[start] == "eq") {
        out << "@SP" << '\n';
        out << "M=M-1" << '\n';
        out << "A=M" << '\n';
        out << "D=M" << '\n';
        out << "@SP" << '\n';
        out << "M=M-1" << '\n';
        out << "A=M" << '\n';
        out << "D=D-M" << '\n';
        out << "@EQ" << i_arith << '\n';
        out << "D;JEQ" << '\n';
        out << "@NEQ" << i_arith << '\n';
        out << "D;JNE" << '\n';

        out << "(EQ" << i_arith << ")" << '\n';
        out << "@SP" << '\n';
        out << "A=M" << '\n';
        out << "M=-1" << '\n';
        out << "@SP" << '\n';
        out << "M=M+1" << '\n';
        out << "@END" << i_arith << '\n';
        out << "D;JMP" << '\n';
        
        out << "(NEQ" << i_arith << ")" << '\n';
        out << "@SP" << '\n';
        out << "A=M" << '\n';
        out << "M=0" << '\n';
        out << "@SP" << '\n';
        out << "M=M+1" << '\n';
        out << "@END" << i_arith << '\n';
        out << "D;JMP" << '\n';
        out << "(END" << i_arith << ")" << '\n';
        ++i_arith;
    }
    if (vec[start] == "lt") {
        out << "@SP" << '\n';
        out << "M=M-1" << '\n';
        out << "A=M" << '\n';
        out << "D=M" << '\n';
        out << "@SP" << '\n';
        out << "M=M-1" << '\n';
        out << "A=M" << '\n';
        out << "D=M-D" << '\n';
        out << "@LT" << i_arith << '\n';
        out << "D;JLT" << '\n';
        out << "@NLT" << i_arith << '\n';
        out << "D;JGE" << '\n';
        
        out << "(LT" << i_arith << ")" << '\n';
        out << "@SP" << '\n';
        out << "A=M" << '\n';
        out << "M=-1" << '\n';
        out << "@SP" << '\n';
        out << "M=M+1" << '\n';
        out << "@END" << i_arith << '\n';
        out << "D;JMP" << '\n';
        
        out << "(NLT" << i_arith << ")" << '\n';
        out << "@SP" << '\n';
        out << "A=M" << '\n';
        out << "M=0" << '\n';
        out << "@SP" << '\n';
        out << "M=M+1" << '\n';
        out << "@END" << i_arith << '\n';
        out << "D;JMP" << '\n';
        out << "(END" << i_arith << ")" << '\n';
        ++i_arith;
    }
    if (vec[start] == "gt") {
        out << "@SP" << '\n';
        out << "M=M-1" << '\n';
        out << "A=M" << '\n';
        out << "D=M" << '\n';
        out << "@SP" << '\n';
        out << "M=M-1" << '\n';
        out << "A=M" << '\n';
        out << "D=M-D" << '\n';
        out << "@GT" << i_arith << '\n';
        out << "D;JGT" << '\n';
        out << "@NGT" << i_arith << '\n';
        out << "D;JLE" << '\n';
        
        
        out << "(GT" << i_arith << ")" << '\n';
        out << "@SP" << '\n';
        out << "A=M" << '\n';
        out << "M=-1" << '\n';
        out << "@SP" << '\n';
        out << "M=M+1" << '\n';
        out << "@END" << i_arith << '\n';
        out << "D;JMP" << '\n';
        
        
        out << "(NGT" << i_arith << ")" << '\n';
        out << "@SP" << '\n';
        out << "A=M" << '\n';
        out << "M=0" << '\n';
        out << "@SP" << '\n';
        out << "M=M+1" << '\n';
        out << "@END" << i_arith << '\n';
        out << "D;JMP" << '\n';
        out << "(END" << i_arith << ")" << '\n';
        ++i_arith;
    }
}
void label_flow(vector<string> &vec, size_t start, ofstream &out) {
    if (vec[start] == "label") {
        out << "(" << vec[start + 1] << ")" << '\n';
    }
    if (vec[start] == "if-goto") {
        out << "@SP" << '\n';
        out << "M=M-1" << '\n';
        out << "A=M" << '\n';
        out << "D=M" << '\n';
        out << "@" << vec[start + 1] << '\n';
        out << "D;JNE" << '\n';
    }
    if (vec[start] == "goto") {
        out << "@" << vec[start + 1] << '\n';
        out << "D;JMP" << '\n';
    }
}
void push(vector<string> &vec, size_t start, ofstream &out) {
    
    if (vec[start + 1] == "constant") {
        out << "@" + vec[start+2] << '\n';
        out << "D=A" << '\n';
        out << "@SP" << '\n';
        out << "A=M" << '\n';
        out << "M=D" << '\n';
        out << "@SP" << '\n';
        out << "M=M+1" << '\n';
    }
    if (vec[start + 1] == "static") {
        out << "@16" << '\n';
        out << "D=A" << '\n';
        out << "@" + vec[start+2] << '\n';
        out << "A=D+A" << '\n';
        out << "D=M" << '\n';
        out << "@SP" << '\n';
        out << "A=M" << '\n';
        out << "M=D" << '\n';
        out << "@SP" << '\n';
        out << "M=M+1" << '\n';
    }
    if (vec[start + 1] == "local" || vec[start + 1] == "this" || vec[start + 1] == "that" || vec[start + 1] == "argument") {
        out << "@" << seg[vec[start + 1]] << '\n';
        out << "D=M" << '\n';
        out << "@" + vec[start+2] << '\n';
        out << "A=D+A" << '\n';
        out << "D=M" << '\n';
        out << "@SP" << '\n';
        out << "A=M" << '\n';
        out << "M=D" << '\n';
        out << "@SP" << '\n';
        out << "M=M+1" << '\n';
    }
    if (vec[start + 1] == "temp") {
        out << "@5" << '\n';
        out << "D=A" << '\n';
        out << "@" + vec[start+2] << '\n';
        out << "A=D+A" << '\n';
        out << "D=M" << '\n';
        out << "@SP" << '\n';
        out << "A=M" << '\n';
        out << "M=D" << '\n';
        out << "@SP" << '\n';
        out << "M=M+1" << '\n';
    }
    if (vec[start + 1] == "pointer") {
        out << "@";
        if (vec[start+2] == "0") out << "THIS" << '\n';
        else out << "THAT" << '\n';
        out << "D=M" << '\n';
        out << "@SP" << '\n';
        out << "A=M" << '\n';
        out << "M=D" << '\n';
        out << "@SP" << '\n';
        out << "M=M+1" << '\n';
    }
}
void pop(vector<string> &vec, size_t start, ofstream &out) {

    if (vec[start + 1] == "local" || vec[start + 1] == "this" || vec[start + 1] == "that" || vec[start + 1] == "argument") {
        out << "@SP" << '\n';
        out << "M=M-1" << '\n';
        out << "@" << seg[vec[start + 1]] << '\n';
        out << "D=M" << '\n';
        out << "@" + vec[start+2] << '\n';
        out << "D=D+A" << '\n';
        out << "@SP" << '\n';
        out << "A=M" << '\n';
        out << "A=M" << '\n';
        out << "A=D+A" << '\n';
        out << "D=A-D" << '\n';
        out << "A=A-D" << '\n';
        out << "M=D" << '\n';
    }
    if (vec[start + 1] == "temp") {
        out << "@5" << '\n';
        out << "D=A" << '\n';
        out << "@" + vec[start+2] << '\n';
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
    if (vec[start + 1] == "static") {
        out << "@16" << '\n';
        out << "D=A" << '\n';
        out << "@" + vec[start+2] << '\n';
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
    if (vec[start + 1] == "pointer") {
        out << "@";
        if (vec[start+2] == "0") out << "THIS" << '\n';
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
void push_const(int k, ofstream &out) {
    out << "@" << k << '\n';
    out << "D=A" << '\n';
    out << "@SP" << '\n';
    out << "A=M" << '\n';
    out << "M=D" << '\n';
    out << "@SP" << '\n';
    out << "M=M+1" << '\n';
}

void solve(ifstream &file, ofstream &out) {
    vector<string> arithmetic_vec = {"add", "sub", "neg", "and", "or", "not", "eq", "lt", "gt"};
    sort(arithmetic_vec.begin(), arithmetic_vec.end());

    string command;
    while (getline(file, command)) {
        if (command.length() == 0 || command[0] == '/') continue;
        command = strip(command);
        if (command.length() == 0 || command[0] == '/') continue;
        vector<string> vec;
        stringstream ss(command);
        string temp;
        while(getline(ss, temp, ' ')) {
            vec.push_back(temp);
        }

        int start = 0;
        if (vec[0] == "push") {
            push(vec, start, out);
        }
        else if (vec[0] == "pop") {
            pop(vec, start, out);
        }
        else if (binary_search(arithmetic_vec.begin(), arithmetic_vec.end(), vec[0])) {
            arithmetic(vec, start, out);
        }
        else if (vec[0] == "label" || vec[0] == "goto" || vec[0] == "if-goto") {
            label_flow(vec, start, out);
        }
        else {
            if (vec[0] == "return") {
                out << "@LCL" << '\n';
                out << "D=M" << '\n';
                out << "@R13" << '\n';
                out << "M=D" << '\n';
                out << "@5" << '\n';
                out << "D=D-A" << '\n';
                out << "D=M" << '\n';
                out << "@R14" << '\n';
                out << "M=D" << '\n';

                out << "@SP" << '\n';
                out << "AM=M-1" << '\n';
                out << "D=M" << '\n';
                out << "@ARG" << '\n';
                out << "A=M" << '\n';
                out << "M=D" << '\n';
                
                out << "@ARG" << '\n';
                out << "D=M" << '\n';
                out << "@SP" << '\n';
                out << "M=D+1" << '\n';
                
                out << "@R13" << '\n';
                out << "M=M-1" << '\n';
                out << "A=M" << '\n';
                out << "D=M" << '\n';
                out << "@THAT" << '\n';
                out << "M=D" << '\n';

                out << "@R13" << '\n';
                out << "M=M-1" << '\n';
                out << "A=M" << '\n';
                out << "D=M" << '\n';
                out << "@THIS" << '\n';
                out << "M=D" << '\n';

                out << "@R13" << '\n';
                out << "M=M-1" << '\n';
                out << "A=M" << '\n';
                out << "D=M" << '\n';
                out << "@ARG" << '\n';
                out << "M=D" << '\n';

                out << "@R13" << '\n';
                out << "M=M-1" << '\n';
                out << "A=M" << '\n';
                out << "D=M" << '\n';
                out << "@LCL" << '\n';
                out << "M=D" << '\n';

                out << "@R14" << '\n';
                out << "0;JMP" << '\n';
                return;
            }
            else if (vec[0] == "function") {
                out << "(" << vec[1] << ")" << '\n';
                vector<string> p = {"push", "constant", "0"};
                int n = stoi(vec[2]);
                while (n--) push_const(0, out);
            }
            else {
                vector<string> p = {"push", "constant"};
                out << "@" << vec[1] << "$" << "retAdd" << i_func << '\n';
                out << "D=A" << '\n';
                out << "@SP" << '\n';
                out << "A=M" << '\n';
                out << "M=D" << '\n';
                out << "@SP" << '\n';
                out << "M=M+1" << '\n';

                
                out << "@LCL" << '\n';
                out << "D=M" << '\n';
                out << "@SP" << '\n';
                out << "A=M" << '\n';
                out << "M=D" << '\n';
                out << "@SP" << '\n';
                out << "M=M+1" << '\n';

                out << "@ARG" << '\n';
                out << "D=M" << '\n';
                out << "@SP" << '\n';
                out << "A=M" << '\n';
                out << "M=D" << '\n';
                out << "@SP" << '\n';
                out << "M=M+1" << '\n';

                out << "@THIS" << '\n';
                out << "D=M" << '\n';
                out << "@SP" << '\n';
                out << "A=M" << '\n';
                out << "M=D" << '\n';
                out << "@SP" << '\n';
                out << "M=M+1" << '\n';

                out << "@THAT" << '\n';
                out << "D=M" << '\n';
                out << "@SP" << '\n';
                out << "A=M" << '\n';
                out << "M=D" << '\n';
                out << "@SP" << '\n';
                out << "M=M+1" << '\n';

                out << "@SP" << '\n';
                out << "D=M" << '\n';
                out << "A=M" << '\n';
                out << "M=D" << '\n';
                out << "@SP" << '\n';
                out << "M=M+1" << '\n';
                
                push_const(5, out);
                push_const(stoi(vec[2]), out);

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

                out << "@SP" << '\n';
                out << "M=M-1" << '\n';
                out << "A=M" << '\n';
                out << "D=M" << '\n';
                out << "@SP" << '\n';
                out << "M=M-1" << '\n';
                out << "A=M" << '\n';
                out << "D=M-D" << '\n';
                
                out << "@ARG" << '\n';
                out << "M=D" << '\n';
                
                out << "@SP" << '\n';
                out << "D=M" << '\n';
                out << "@LCL" << '\n';
                out << "M=D" << '\n';

                p.clear(); p = {"goto", vec[1]};
                label_flow(p, 0, out);

                out << "(" << vec[1] << "$" << "retAdd" << i_func << ")" << '\n';
                ++i_func;
                string ff;
                for (int i = 0; i < vec[1].length(); ++i) {
                    if (vec[1][i] == '.') break;
                    ff.push_back(vec[1][i]);
                }
                ifstream ffx(ff + ".vm");
                solve(ffx, out);
            }
        }
    }
}

int main() {
    ifstream file("StackTest.vm");
    ofstream out("StackTest.asm");
    out << "@256" << '\n';
    out << "D=A" << '\n';
    out << "@SP" << '\n';
    out << "M=D" << '\n';
    solve(file, out);
}