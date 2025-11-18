#include <fstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <sstream>
#include <iostream>
using namespace std;

class VMCoder {
    ofstream hack_output;
    int jump_id = 0;
    int call_id = 0;
    unordered_map<string, string> seg_ptrs;

public:
    VMCoder(const string &output_filename) {
        hack_output.open(output_filename);
        seg_ptrs = {
            {"local", "LCL"},
            {"argument", "ARG"}, 
            {"this", "THIS"},
            {"that", "THAT"}
        };
    }

    ~VMCoder() {
        if (hack_output.is_open()) hack_output.close();
    }

    static string strip_leading_ws(const string &text) {
        size_t start = text.find_first_not_of(" \t");
        return (start == string::npos) ? "" : text.substr(start);
    }

    static vector<string> split_command(const string &command) {
        vector<string> parts;
        istringstream stream(command);
        string part;
        while (stream >> part) parts.push_back(part);
        return parts;
    }

    void write_asm(const string &code = "") {
        hack_output << code << '\n';
    }

    void write_debug_comment(const string &vm_cmd) {
        write_asm("// " + vm_cmd);
    }

    void setup_memory() {
        write_asm("@256");
        write_asm("D=A");
        write_asm("@SP");
        write_asm("M=D");
    }

    void handle_math_logic(const string &operation) {
        if (operation == "add" || operation == "sub" || operation == "and" || operation == "or") {
            write_asm("@SP");
            write_asm("AM=M-1");
            write_asm("D=M");
            write_asm("@SP");
            write_asm("A=M-1");
            if (operation == "add") write_asm("M=M+D");
            else if (operation == "sub") write_asm("M=M-D");
            else if (operation == "and") write_asm("M=M&D");
            else write_asm("M=M|D");
            return;
        }

        if (operation == "neg" || operation == "not") {
            write_asm("@SP");
            write_asm("A=M-1");
            if (operation == "neg") write_asm("M=-M");
            else write_asm("M=!M");
            return;
        }

        if (operation == "eq" || operation == "lt" || operation == "gt") {
            string true_label = "MATH_TRUE_" + to_string(jump_id);
            string end_label = "MATH_END_" + to_string(jump_id);
            jump_id++;
            write_asm("@SP");
            write_asm("AM=M-1");
            write_asm("D=M");
            write_asm("@SP");
            write_asm("A=M-1");
            write_asm("D=M-D");
            write_asm("M=0");
            write_asm("@" + true_label);
            if (operation == "eq") write_asm("D;JEQ");
            else if (operation == "lt") write_asm("D;JLT");
            else write_asm("D;JGT");
            write_asm("@" + end_label);
            write_asm("0;JMP");
            write_asm("(" + true_label + ")");
            write_asm("@SP");
            write_asm("A=M-1");
            write_asm("M=-1");
            write_asm("(" + end_label + ")");
            return;
        }
    }

    void push_immediate(const string &val) {
        write_asm("@" + val);
        write_asm("D=A");
        write_asm("@SP");
        write_asm("A=M");
        write_asm("M=D");
        write_asm("@SP");
        write_asm("M=M+1");
    }

    void push_from_seg(const string &segment, const string &offset, const string &file_id) {
        if (segment == "constant") {
            push_immediate(offset);
            return;
        }
        
        if (segment == "static") {
            write_asm("@" + file_id + "." + offset);
            write_asm("D=M");
            write_asm("@SP");
            write_asm("A=M");
            write_asm("M=D");
            write_asm("@SP");
            write_asm("M=M+1");
            return;
        }

        if (segment == "temp") {
            write_asm("@5");
            write_asm("D=A");
            write_asm("@" + offset);
            write_asm("A=D+A");
            write_asm("D=M");
            write_asm("@SP");
            write_asm("A=M");
            write_asm("M=D");
            write_asm("@SP");
            write_asm("M=M+1");
            return;
        }

        if (segment == "pointer") {
            if (offset == "0") write_asm("@THIS");
            else write_asm("@THAT");
            write_asm("D=M");
            write_asm("@SP");
            write_asm("A=M");
            write_asm("M=D");
            write_asm("@SP");
            write_asm("M=M+1");
            return;
        }

        string base_ptr = seg_ptrs[segment];
        write_asm("@" + base_ptr);
        write_asm("D=M");
        write_asm("@" + offset);
        write_asm("A=D+A");
        write_asm("D=M");
        write_asm("@SP");
        write_asm("A=M");
        write_asm("M=D");
        write_asm("@SP");
        write_asm("M=M+1");
    }

    void pop_to_seg(const string &segment, const string &offset, const string &file_id) {
        if (segment == "static") {
            write_asm("@SP");
            write_asm("AM=M-1");
            write_asm("D=M");
            write_asm("@" + file_id + "." + offset);
            write_asm("M=D");
            return;
        }

        if (segment == "temp") {
            write_asm("@5");
            write_asm("D=A");
            write_asm("@" + offset);
            write_asm("D=D+A");
            write_asm("@R15");
            write_asm("M=D");
            write_asm("@SP");
            write_asm("AM=M-1");
            write_asm("D=M");
            write_asm("@R15");
            write_asm("A=M");
            write_asm("M=D");
            return;
        }

        if (segment == "pointer") {
            write_asm("@SP");
            write_asm("AM=M-1");
            write_asm("D=M");
            if (offset == "0") write_asm("@THIS");
            else write_asm("@THAT");
            write_asm("M=D");
            return;
        }

        string base_ptr = seg_ptrs[segment];
        write_asm("@" + base_ptr);
        write_asm("D=M");
        write_asm("@" + offset);
        write_asm("D=D+A");
        write_asm("@R15");
        write_asm("M=D");
        write_asm("@SP");
        write_asm("AM=M-1");
        write_asm("D=M");
        write_asm("@R15");
        write_asm("A=M");
        write_asm("M=D");
    }

    void define_label(const string &label_name) {
        write_asm("(" + label_name + ")");
    }

    void jump_to_label(const string &label_name) {
        write_asm("@" + label_name);
        write_asm("0;JMP");
    }

    void jump_if_true(const string &label_name) {
        write_asm("@SP");
        write_asm("AM=M-1");
        write_asm("D=M");
        write_asm("@" + label_name);
        write_asm("D;JNE");
    }

    void define_function(const string &func_name, int var_count) {
        write_asm("(" + func_name + ")");
        for (int i = 0; i < var_count; ++i) {
            push_immediate("0");
        }
    }

    void call_function(const string &func_name, int arg_count) {
        string return_label = "RETURN_" + to_string(call_id++);
        write_asm("@" + return_label);
        write_asm("D=A");
        write_asm("@SP");
        write_asm("A=M");
        write_asm("M=D");
        write_asm("@SP");
        write_asm("M=M+1");
        vector<string> ptrs = {"LCL", "ARG", "THIS", "THAT"};
        for (const string &ptr : ptrs) {
            write_asm("@" + ptr);
            write_asm("D=M");
            write_asm("@SP");
            write_asm("A=M");
            write_asm("M=D");
            write_asm("@SP");
            write_asm("M=M+1");
        }
        write_asm("@SP");
        write_asm("D=M");
        write_asm("@ARG");
        write_asm("M=D");
        write_asm("@5");
        write_asm("D=A");
        write_asm("@" + to_string(arg_count));
        write_asm("D=D+A");
        write_asm("@ARG");
        write_asm("M=M-D");
        write_asm("@SP");
        write_asm("D=M");
        write_asm("@LCL");
        write_asm("M=D");
        write_asm("@" + func_name);
        write_asm("0;JMP");
        write_asm("(" + return_label + ")");
    }

    void function_return() {
        write_asm("@LCL");
        write_asm("D=M");
        write_asm("@R13");
        write_asm("M=D");
        write_asm("@5");
        write_asm("A=D-A");
        write_asm("D=M");
        write_asm("@R14");
        write_asm("M=D");
        write_asm("@SP");
        write_asm("A=M-1");
        write_asm("D=M");
        write_asm("@ARG");
        write_asm("A=M");
        write_asm("M=D");
        write_asm("@ARG");
        write_asm("D=M+1");
        write_asm("@SP");
        write_asm("M=D");
        vector<string> ptrs = {"THAT", "THIS", "ARG", "LCL"};
        for (const string &ptr : ptrs) {
            write_asm("@R13");
            write_asm("AM=M-1");
            write_asm("D=M");
            write_asm("@" + ptr);
            write_asm("M=D");
        }
        write_asm("@R14");
        write_asm("A=M");
        write_asm("0;JMP");
    }

    void process_vm_command(const vector<string> &cmd_parts, const string &current_file) {
        if (cmd_parts.empty()) return;
        const string &operation = cmd_parts[0];
        if (operation == "push") {
            if (cmd_parts.size() >= 3)
                push_from_seg(cmd_parts[1], cmd_parts[2], current_file);
        } else if (operation == "pop") {
            if (cmd_parts.size() >= 3)
                pop_to_seg(cmd_parts[1], cmd_parts[2], current_file);
        } else if (operation == "label") {
            if (cmd_parts.size() >= 2)
                define_label(cmd_parts[1]);
        } else if (operation == "goto") {
            if (cmd_parts.size() >= 2)
                jump_to_label(cmd_parts[1]);
        } else if (operation == "if-goto") {
            if (cmd_parts.size() >= 2)
                jump_if_true(cmd_parts[1]);
        } else if (operation == "function") {
            if (cmd_parts.size() >= 3)
                define_function(cmd_parts[1], stoi(cmd_parts[2]));
        } else if (operation == "call") {
            if (cmd_parts.size() >= 3)
                call_function(cmd_parts[1], stoi(cmd_parts[2]));
        } else if (operation == "return") {
            function_return();
        } else {
            handle_math_logic(operation);
        }
    }

    void convert_vm_files(const vector<string> &vm_files) {
        setup_memory();
        call_function("Sys.init", 0);
        for (const string &filename : vm_files) {
            ifstream input_file(filename);
            if (!input_file.is_open()) {
                cerr << "Cannot open VM file: " << filename << endl;
                continue;
            }
            string vm_line;
            string file_base = filename;
            if (file_base.size() > 3 && file_base.substr(file_base.size()-3) == ".vm") {
                file_base = file_base.substr(0, file_base.size()-3);
            }
            while (getline(input_file, vm_line)) {
                if (vm_line.empty()) continue;
                string clean_line = strip_leading_ws(vm_line);
                if (clean_line.empty()) continue;
                if (clean_line.substr(0, 2) == "//") continue;
                size_t comment_start = clean_line.find("//");
                if (comment_start != string::npos) {
                    clean_line = clean_line.substr(0, comment_start);
                }
                clean_line = strip_leading_ws(clean_line);
                if (clean_line.empty()) continue;
                write_debug_comment(clean_line);
                vector<string> command_parts = split_command(clean_line);
                process_vm_command(command_parts, file_base);
            }
            input_file.close();
        }
    }
};

int main() {
    vector<string> vm_sources = {"Sys.vm", "Class1.vm", "Class2.vm"};
    VMCoder code_generator("StaticsTest.asm");
    code_generator.convert_vm_files(vm_sources);
    cout << "VM translation completed: StaticsTest.asm" << endl;
    return 0;
}