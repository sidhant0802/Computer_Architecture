/*
TITLE        : SIMPLEX Machine Emulator
FILE_NAME    : emu.cpp   
AUTHOR       : Sidhant Nirupam
ROLL NO.     : 2401CS20

Declaration of Authorship:
This emu.cpp file is part of the miniproject of CS2206 (Computer Architecture) at the 
department of Computer Science and Engineering, IIT Patna .
*/

#include <bits/stdc++.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <regex>
using namespace std;
// map that converts opcode -> mnemonic name
map<int, string> opcodeMap;
// Instruction Set Architecture mapping
void populateopcodemap(){
    opcodeMap[0] = "ldc";     opcodeMap[1] = "adc";
    opcodeMap[2] = "ldl";     opcodeMap[3] = "stl";
    opcodeMap[4] = "ldnl";    opcodeMap[5] = "stnl";
    opcodeMap[6] = "add";     opcodeMap[7] = "sub";
    opcodeMap[8] = "shl";     opcodeMap[9] = "shr";
    opcodeMap[10] = "adj";    opcodeMap[11] = "a2sp";
    opcodeMap[12] = "sp2a";   opcodeMap[13] = "call";
    opcodeMap[14] = "return"; opcodeMap[15] = "brz";
    opcodeMap[16] = "brlz";   opcodeMap[17] = "br";
    opcodeMap[18] = "HALT";   opcodeMap[-1] = "data";
    opcodeMap[-2] = "SET";
}

// emulator registers and memory
int memoryArr[10000], A = 0, B = 0, PC = 0, SP = 9999;

// convert integer to 8 digit hexadecimal string
// used while printing registers and memory
string itohex(int value) {
    string hex = "0123456789abcdef";
    string ans = "";
    for (int i = 0; i < 8; i++) {
        int digit = value & 15;   // last 4 bits
        ans = hex[digit] + ans;   // prepend
        value = value >> 4;       // shift right
    }
    return ans;
}

// prints memory content in formatted form
void Memory_dump(ofstream &traceFile,int PC){
    cout << "\n\t\t   Dumping from memory   \t\t\n";
    traceFile << "\n\t\t   Dumping from memory   \t\t\n";
    for (int i = 0; i < PC; i++){
        // print 4 memory values per row
        if (i % 4){
            cout << itohex(memoryArr[i]) << " ";
            traceFile << itohex(memoryArr[i]) << " ";
        }
        else{
            cout << "\n"<< itohex(i) << "\t" << itohex(memoryArr[i]) << " ";

            traceFile<<"\n"<< itohex(i) << "\t" << itohex(memoryArr[i]) << " ";
        }
    }
    cout << endl;
}

// executes program instruction by instruction
// also prints register values for tracing
void trace(ofstream &traceptr, int PC){
    cout << "\n\t\t---Tracing instructions---\t\t\n\n";
    traceptr << "\n\t\t---Tracing instructions---\t\t\n\n";
    // opcodes which modify PC
    set<int> pcOffsetOps{15, 13, 16, 17};
    bool halt = false; // flag to stop execution
    int executedCount = 0;  // count number of executed instructions
    while(1){
        
        int instruction = memoryArr[PC];

        // variables used for signed conversion from hexadecimal
        int maxOpcode = 0xff;
        unsigned long hex_max = stoul("ffffffff", nullptr, 16);
        int int_max = static_cast<int>(hex_max);
        int tempOpcode = instruction & 0xff;
        string opcodeHex = itohex(tempOpcode).substr(6, 2);
        int opcode = stoi(opcodeHex, nullptr, 16);

        if (opcodeHex[0] >= '8')
            opcode = -(maxOpcode - opcode + 1);
        // Extract operand (remaining 24 bits)
        int operand = instruction & 0xffffff00;

        if (operand & (1 << 31)){
            operand = -(int_max - operand + 1);
        }
        operand = operand >> 8;

        // print trace line
        if (opcodeMap.find(opcode) != opcodeMap.end()){
            cout << "PC: " << itohex(PC)<< "\tSP: " << itohex(SP)<< "\tA: " << itohex(A)<< "\tB: " << itohex(B)<< "\t" << opcodeMap[opcode]<< " " << operand << endl;
            traceptr << "PC: " << itohex(PC)<< "\tSP: " << itohex(SP)<< "\tA: " << itohex(A)<< "\tB: " << itohex(B) << "\t" << opcodeMap[opcode]<< " " << operand << endl;
        }
        else{
            halt = true;
        }
        // execute instruction
        if (opcode == 0) { B = A; A = operand; }
        else if (opcode == 1) { A += operand; }
        else if (opcode == 2) { B = A; A = memoryArr[SP + operand]; }
        else if (opcode == 3) { memoryArr[SP + operand] = A; A = B; }
        else if (opcode == 4) { A = memoryArr[A + operand]; }
        else if (opcode == 5) { memoryArr[A + operand] = B; }
        else if (opcode == 6) { A += B; }
        else if (opcode == 7) { A = B - A; }
        else if (opcode == 8) { A = B << A; }
        else if (opcode == 9) { A = B >> A; }
        else if (opcode == 10) { SP += operand; }
        else if (opcode == 11) { SP = A; A = B; }
        else if (opcode == 12) { B = A; A = SP; }
        else if (opcode == 13) { B = A; A = PC; PC += operand; }
        else if (opcode == 14){
            if (PC == A && A == B)
                halt = true;
            PC=A;
            A=B;
        }
        else if (opcode == 15) { if (A == 0) PC += operand; }
        else if (opcode == 16) { if (A < 0) PC += operand; }
        else if (opcode == 17) { PC += operand; }
        else if (opcode == 18) { halt = true; }

        // to protect stack overflow 
        if (SP >= 10000){
            cout << "SP exceeding the memory at PC: " << PC << endl;
            halt = true;
        }
        // detect infinite loops
        if (pcOffsetOps.count(opcode) && operand == -1){
            cout << "Infinite loop detected" << endl;
            halt = true;
        }
        if (halt)
            break;
        //move to next instruction
        PC++;
        executedCount++;
    }
    cout << executedCount << " number of instructions executed!" << endl;
}

int main(int a1, char *argv[]){
    // check if correct number of arguments are given
    if (a1!=3){
        cout<<"Instructions for use:\n./emu [option] file.o\n";
        cout<<"[option] can be one of the following:\n";
        cout<<"\t-t : print trace of the code executed." << endl;
        cout<<"\t-b : Print memory dump before program execution." << endl;
        cout<<"\t-a : Show memory dump after program execution." << endl;
        cout<<"\t-ISA\tdisplay ISA" << endl;
        return 0;
    }
    //initialize opcode to mnemonic mapping
    populateopcodemap();
    string mode = argv[1], input_file = argv[2];
    int dotpos = -1;
    // locate extension of file
    for (int i = 0; i < input_file.length(); i++){
        if (input_file[i] == '.'){
            dotpos = i;
            break;
        }
    }
    // if no extension found then invalid file
    if (dotpos == -1){
        cout << "Input filename is wrong\n";
        return 0;
    }
    //ensure the file is an object file (.o)
    if (input_file.substr(dotpos, 2) != ".o"){
        cout << "Not an object file\n";
        return 0;
    }
    string traceFile = input_file.substr(0, dotpos) + ".trace";
    ifstream inptr(input_file);
    ofstream outptr(traceFile);
    if (!inptr){
        cout << "Error in opening file " << input_file << "\n";
        return 0;
    }
    if (!outptr){
        cout << "Error in opening file " << traceFile << "\n";
        return 0;
    }
    string ln;
    getline(inptr, ln);
    // file empty check
    if (!ln.length()){
        cout << "File is empty\n";
        exit(-1);
    }
    int maxOperand = stoi("ffffff", nullptr, 16);
    int line_no = 0;
    int maxOpcode = stoi("ff", nullptr, 16);
    int i = 0;
    // load instructions from object file
    while(i<ln.length()){
        string hexcode = ln.substr(i, 8);
        unsigned long valinhex = stoul(hexcode, nullptr, 16);
        int instr = static_cast<int>(valinhex);

        string xyz = hexcode.substr(6, 2);
        int opc = stoi(xyz, nullptr, 16);
        if (xyz[0] >= '8')
            opc = -(maxOpcode - opc + 1);
        // extract operand (first 6 hex digits)
        xyz = hexcode.substr(0, 6);
        int opr = stoi(xyz, nullptr, 16);
        // store instruction or operand into memory
        if (xyz[0] >= '8')
            opr = -(maxOperand - opr + 1);
        if (opc < 0)
            memoryArr[line_no] = opr;
        else
            memoryArr[line_no] = instr;
        i += 8;
        line_no++;
    }
   if(mode[1] == 'I'){
    cout << "Opcode  Mnemonic  Operand\n"
         << "        data      value\n"
         << "0       ldc       value\n"
         << "1       adc       value\n"
         << "2       ldl       value\n"
         << "3       stl       value\n"
         << "4       ldnl      value\n"
         << "5       stnl      value\n"
         << "6       add\n"
         << "7       sub\n"
         << "8       shl\n"
         << "9       shr\n"
         << "10      adj       value\n"
         << "11      a2sp\n"
         << "12      sp2a\n"
         << "13      call      offset\n"
         << "14      return\n"
         << "15      brz       offset\n"
         << "16      brlz      offset\n"
         << "17      br        offset\n"
         << "18      HALT\n"
         << "        SET       value\n";
    }
    //if option -b → show memory before execution
    if (mode[1] == 'b')
        Memory_dump(outptr, line_no);
    //if option -t → run trace execution
    if (mode[1] == 't')
        trace(outptr, PC);
    //if option -a → run program then show memory dump
    if (mode[1] == 'a'){
        trace(outptr, PC);
        Memory_dump(outptr, line_no);
    }
    return 0;
}