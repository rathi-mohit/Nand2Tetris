#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <filesystem>
#include <unordered_map>
#include <stdexcept>

// Forward declaration
namespace fs = std::filesystem;

// --- Parser Class ---
// Reads a VM file, parses commands, and provides convenient access to their components.
// It knows nothing about the output assembly code.
class Parser {
public:
    // Opens the input file and gets ready to parse it.
    Parser(const std::string& inputFilename) : inputFile(inputFilename) {
        if (!inputFile.is_open()) {
            throw std::runtime_error("Error: Could not open input file " + inputFilename);
        }
    }

    // Checks if there are more commands in the input.
    bool hasMoreCommands() {
        return inputFile.peek() != EOF;
    }

    // Reads the next command and parses it.
    void advance() {
        std::string line;
        while (std::getline(inputFile, line)) {
            // Strip comments and whitespace
            auto commentPos = line.find("//");
            if (commentPos != std::string::npos) {
                line = line.substr(0, commentPos);
            }
            line = strip(line);

            if (!line.empty()) {
                currentCommand = line;
                parseCommand();
                return;
            }
        }
        currentCommand = ""; // End of file
    }

    // Getters for the parsed command components
    std::string commandType() const { return cmdType; }
    std::string arg1() const { return arg1Str; }
    int arg2() const { return arg2Int; }

private:
    std::ifstream inputFile;
    std::string currentCommand;
    std::string cmdType;
    std::string arg1Str;
    int arg2Int = 0;

    // Helper to strip leading whitespace
    std::string strip(const std::string& s) {
        size_t first = s.find_first_not_of(" \t\r\n");
        if (std::string::npos == first) return "";
        size_t last = s.find_last_not_of(" \t\r\n");
        return s.substr(first, (last - first + 1));
    }
    
    // Parses the current command into its constituent parts.
    void parseCommand() {
        std::stringstream ss(currentCommand);
        std::string firstWord;
        ss >> firstWord;

        if (firstWord == "push" || firstWord == "pop" || firstWord == "function" || firstWord == "call") {
            if (firstWord == "push") cmdType = "C_PUSH";
            else if (firstWord == "pop") cmdType = "C_POP";
            else if (firstWord == "function") cmdType = "C_FUNCTION";
            else cmdType = "C_CALL";
            
            ss >> arg1Str;
            ss >> arg2Int;
        } else if (firstWord == "label" || firstWord == "goto" || firstWord == "if-goto") {
            if (firstWord == "label") cmdType = "C_LABEL";
            else if (firstWord == "goto") cmdType = "C_GOTO";
            else cmdType = "C_IF";
            
            ss >> arg1Str;
        } else if (firstWord == "return") {
            cmdType = "C_RETURN";
        } else { // It must be an arithmetic command
            cmdType = "C_ARITHMETIC";
            arg1Str = firstWord;
        }
    }
};


// --- CodeWriter Class ---
// Generates assembly code from the parsed VM command components.
// It knows nothing about parsing the source file.
class CodeWriter {
public:
    // Opens the output file and gets ready to write into it.
    CodeWriter(const std::string& outputFilename) : outputFile(outputFilename) {
        if (!outputFile.is_open()) {
            throw std::runtime_error("Error: Could not open output file " + outputFilename);
        }
    }

    // Informs the CodeWriter that the translation of a new VM file has started.
    void setFileName(const std::string& filename) {
        currentFileName = fs::path(filename).stem().string();
    }
    
    // Writes the assembly code that is the translation of the given arithmetic command.
    void writeArithmetic(const std::string& command) {
        outputFile << "// " << command << "\n";
        if (command == "add") {
            outputFile << "@SP\nAM=M-1\nD=M\nA=A-1\nM=M+D\n";
        } else if (command == "sub") {
            outputFile << "@SP\nAM=M-1\nD=M\nA=A-1\nM=M-D\n";
        } else if (command == "neg") {
            outputFile << "@SP\nA=M-1\nM=-M\n";
        } else if (command == "eq" || command == "gt" || command == "lt") {
            std::string jumpType;
            if (command == "eq") jumpType = "JEQ";
            else if (command == "gt") jumpType = "JGT";
            else if (command == "lt") jumpType = "JLT";
            
            std::string trueLabel = "JUMP_TRUE_" + std::to_string(labelCounter);
            std::string endLabel = "JUMP_END_" + std::to_string(labelCounter++);
            
            outputFile << "@SP\nAM=M-1\nD=M\nA=A-1\nD=M-D\n"; // D = x - y
            outputFile << "@" << trueLabel << "\nD;" << jumpType << "\n";
            // False case
            outputFile << "@SP\nA=M-1\nM=0\n";
            outputFile << "@" << endLabel << "\n0;JMP\n";
            // True case
            outputFile << "(" << trueLabel << ")\n@SP\nA=M-1\nM=-1\n";
            outputFile << "(" << endLabel << ")\n";
        } else if (command == "and") {
            outputFile << "@SP\nAM=M-1\nD=M\nA=A-1\nM=M&D\n";
        } else if (command == "or") {
            outputFile << "@SP\nAM=M-1\nD=M\nA=A-1\nM=M|D\n";
        } else if (command == "not") {
            outputFile << "@SP\nA=M-1\nM=!M\n";
        }
    }

    // Writes the assembly code for a push or pop command.
    void writePushPop(const std::string& command, const std::string& segment, int index) {
        outputFile << "// " << command << " " << segment << " " << index << "\n";
        if (command == "C_PUSH") {
            if (segment == "constant") {
                outputFile << "@" << index << "\nD=A\n";
            } else if (segment == "local" || segment == "argument" || segment == "this" || segment == "that") {
                outputFile << "@" << segmentMap.at(segment) << "\nD=M\n@" << index << "\nA=D+A\nD=M\n";
            } else if (segment == "temp") {
                outputFile << "@R5\nD=A\n@" << index << "\nA=D+A\nD=M\n";
            } else if (segment == "pointer") {
                outputFile << "@" << (index == 0 ? "THIS" : "THAT") << "\nD=M\n";
            } else if (segment == "static") {
                outputFile << "@" << currentFileName << "." << index << "\nD=M\n";
            }
            // Push D onto stack
            outputFile << "@SP\nA=M\nM=D\n@SP\nM=M+1\n";
        } else { // C_POP
            if (segment == "local" || segment == "argument" || segment == "this" || segment == "that") {
                outputFile << "@" << segmentMap.at(segment) << "\nD=M\n@" << index << "\nD=D+A\n";
            } else if (segment == "temp") {
                outputFile << "@R5\nD=A\n@" << index << "\nD=D+A\n";
            } else if (segment == "pointer") {
                outputFile << "@" << (index == 0 ? "THIS" : "THAT") << "\nD=A\n";
            } else if (segment == "static") {
                outputFile << "@" << currentFileName << "." << index << "\nD=A\n";
            }
            // Store target address in R13
            outputFile << "@R13\nM=D\n";
            // Pop from stack
            outputFile << "@SP\nAM=M-1\nD=M\n";
            // Store in target
            outputFile << "@R13\nA=M\nM=D\n";
        }
    }

    // Writes the assembly code that effects the bootstrap (initialization) code.
    // This code must be placed at the beginning of the output file.
    void writeInit() {
        outputFile << "// Bootstrap Code\n";
        outputFile << "@256\nD=A\n@SP\nM=D\n";
        writeCall("Sys.init", 0);
    }
    
    void writeLabel(const std::string& label) {
        outputFile << "// label " << label << "\n";
        outputFile << "(" << label << ")\n";
    }

    void writeGoto(const std::string& label) {
        outputFile << "// goto " << label << "\n";
        outputFile << "@" << label << "\n0;JMP\n";
    }

    void writeIf(const std::string& label) {
        outputFile << "// if-goto " << label << "\n";
        outputFile << "@SP\nAM=M-1\nD=M\n";
        outputFile << "@" << label << "\nD;JNE\n";
    }

    void writeCall(const std::string& functionName, int nArgs) {
        outputFile << "// call " << functionName << " " << nArgs << "\n";
        std::string returnLabel = functionName + "$ret." + std::to_string(labelCounter++);
        
        // Push return-address
        outputFile << "@" << returnLabel << "\nD=A\n@SP\nA=M\nM=D\n@SP\nM=M+1\n";
        // Push LCL, ARG, THIS, THAT
        for (const auto& seg : {"LCL", "ARG", "THIS", "THAT"}) {
            outputFile << "@" << seg << "\nD=M\n@SP\nA=M\nM=D\n@SP\nM=M+1\n";
        }
        // Reposition ARG: ARG = SP - 5 - nArgs
        outputFile << "@SP\nD=M\n@5\nD=D-A\n@" << nArgs << "\nD=D-A\n@ARG\nM=D\n";
        // Reposition LCL: LCL = SP
        outputFile << "@SP\nD=M\n@LCL\nM=D\n";
        // goto functionName
        writeGoto(functionName);
        // (return-address label)
        writeLabel(returnLabel);
    }

    void writeReturn() {
        outputFile << "// return\n";
        // endFrame = LCL
        outputFile << "@LCL\nD=M\n@R13\nM=D\n"; // R13 (endFrame)
        // retAddr = *(endFrame - 5)
        outputFile << "@5\nA=D-A\nD=M\n@R14\nM=D\n"; // R14 (retAddr)
        // *ARG = pop()
        outputFile << "@SP\nAM=M-1\nD=M\n@ARG\nA=M\nM=D\n";
        // SP = ARG + 1
        outputFile << "@ARG\nD=M+1\n@SP\nM=D\n";
        // Restore THAT, THIS, ARG, LCL
        for (const auto& seg : {"THAT", "THIS", "ARG", "LCL"}) {
            outputFile << "@R13\nAM=M-1\nD=M\n@" << seg << "\nM=D\n";
        }
        // goto retAddr
        outputFile << "@R14\nA=M\n0;JMP\n";
    }

    void writeFunction(const std::string& functionName, int nLocals) {
        outputFile << "// function " << functionName << " " << nLocals << "\n";
        writeLabel(functionName);
        for (int i = 0; i < nLocals; ++i) {
            writePushPop("C_PUSH", "constant", 0);
        }
    }

    // Closes the output file.
    void close() {
        outputFile.close();
    }

private:
    std::ofstream outputFile;
    std::string currentFileName;
    int labelCounter = 0;
    const std::unordered_map<std::string, std::string> segmentMap = {
        {"local", "LCL"}, {"argument", "ARG"}, {"this", "THIS"}, {"that", "THAT"}
    };
};


// --- Main Driver ---
int main(int argc, char* argv[]) {

    std::string inputPath = "D:/Nand2Tetris/my_projects/8/FunctionCalls/FibonacciElement/";
    std::string outputFilename = "FibonacciElement.asm";
    std::vector<std::string> vmFiles;
    
    fs::path path(inputPath);

    if (fs::is_directory(path)) {
        outputFilename = path.string() + "/" + path.stem().string() + ".asm";
        for (const auto& entry : fs::directory_iterator(path)) {
            if (entry.path().extension() == ".vm") {
                vmFiles.push_back(entry.path().string());
            }
        }
    } else if (fs::is_regular_file(path) && path.extension() == ".vm") {
        outputFilename = path.parent_path().string() + "/" + path.stem().string() + ".asm";
        vmFiles.push_back(path.string());
    } else {
        std::cerr << "Error: Input must be a .vm file or a directory containing .vm files." << std::endl;
        return 1;
    }

    try {
        CodeWriter writer(outputFilename);
        
        // Write bootstrap code only if Sys.vm exists (which implies a multi-file program)
        bool hasSysVm = false;
        for(const auto& file : vmFiles) {
            if (fs::path(file).stem().string() == "Sys") {
                hasSysVm = true;
                break;
            }
        }
        if (hasSysVm) {
            writer.writeInit();
        }

        for (const auto& vmFile : vmFiles) {
            Parser parser(vmFile);
            writer.setFileName(vmFile);
            
            while(parser.hasMoreCommands()) {
                parser.advance();
                std::string cmdType = parser.commandType();

                if (cmdType == "C_ARITHMETIC") {
                    writer.writeArithmetic(parser.arg1());
                } else if (cmdType == "C_PUSH" || cmdType == "C_POP") {
                    writer.writePushPop(cmdType, parser.arg1(), parser.arg2());
                } else if (cmdType == "C_LABEL") {
                    writer.writeLabel(parser.arg1());
                } else if (cmdType == "C_GOTO") {
                    writer.writeGoto(parser.arg1());
                } else if (cmdType == "C_IF") {
                    writer.writeIf(parser.arg1());
                } else if (cmdType == "C_FUNCTION") {
                    writer.writeFunction(parser.arg1(), parser.arg2());
                } else if (cmdType == "C_CALL") {
                    writer.writeCall(parser.arg1(), parser.arg2());
                } else if (cmdType == "C_RETURN") {
                    writer.writeReturn();
                }
            }
        }
        
        writer.close();
        std::cout << "Translation successful. Output written to " << outputFilename << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "An error occurred: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
