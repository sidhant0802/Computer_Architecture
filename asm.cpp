/*
TITLE        : SIMPLEX Two Pass Assembler
FILE_NAME    : asm.cpp   
AUTHOR       : Sidhant Nirupam
ROLL NO.     : 2401CS20

Declaration of Authorship:
This asm.cpp file is part of the miniproject of CS2206 (Computer Architecture) at the 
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

map<string, pair<int, int>> opcode;
// Mapper of instruction to opcode
void opcode_function(map<string, pair<int, int>> &opcode){
    opcode["ldc"]={0, 1};  opcode["adc"]={1, 1};
    opcode["ldl"]={2, 1};  opcode["stl"]={3, 1};
    opcode["ldnl"]={4, 1}; opcode["stnl"]={5, 1};
    opcode["add"]={6, 0};  opcode["sub"]={7, 0};
    opcode["shl"]={8, 0};  opcode["shr"]={9, 0};
    opcode["adj"]={10, 1}; opcode["a2sp"]={11, 0};
    opcode["sp2a"]={12, 0}; opcode["call"]={13, 1};
    opcode["return"]={14, 0}; opcode["brz"]={15, 1};
    opcode["brlz"]={16, 1};   opcode["br"]={17, 1};
    opcode["HALT"]={18, 0};   opcode["data"]={-1, 1};
    opcode["SET"]={-2, 1};
}

// n-base numbers conversion
int convertBase(string &s, int start, int base){
    // if base is not decimal, direct conversion
    if(base != 10){
        return stoi(s, nullptr, base);
    }
    int sign = 1;
    int pos = 0;
    // check sign
    if(s[0] == '-' || s[0] == '+'){
        if(s[0] == '-')
            sign = -1;
        pos = 1;
    }
    // extract numeric part
    string temp = s.substr(pos);
    int result = stoi(temp, nullptr, 10);
    return sign * result;
}

// Converts an integer value to an 8-character hexadecimal string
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

map<int, pair<string, string>> instructions;
vector<pair<int, int>> machinecode; // to store {operand, opcode}
map<string, int> labels; // stores all labels and their corresponding PC values
map<int, string> errors; // stores error messages along with the line number
map<string, int>setlabels;

string instruction_final(const pair<int,int>p){
    int num=(p.first << 8)|p.second;
    return itohex(num);
}

// subroutine to remove whitespaces from left and right side of a string
void strip(string &s) {
    int start = 0, end = s.size() - 1;

    // remove leading spaces
    while (start < s.size() && isspace(s[start])) start++;

    // remove trailing spaces
    while (end >= start && isspace(s[end])) end--;

    s = s.substr(start, end - start + 1);
}


// fetch operand value 
void getArg(string &oprnd, int &arg, int op, int pc){
    // Check whether the operand represents a label
    if(!((oprnd[0]<='z'&&oprnd[0]>='a')||(oprnd[0]<='Z'&&oprnd[0]>='A'))){
        if (oprnd.substr(0, 2) == "0x"){
    arg = stoi(oprnd, nullptr, 16);
}
else if (oprnd[0] == '0' && oprnd.length() > 1){
    arg = stoi(oprnd, nullptr, 8);
}
else{
    arg = stoi(oprnd, nullptr, 10);
}
    }

    // oprnd is a value
    else{
        // if label's value is ovrwritten by SET instruction then we need to fetch its value from here
        if (setlabels.count(oprnd))
            arg=setlabels[oprnd];
        else
            arg = labels[oprnd];
    }
    // For branch and call instructions, convert the operand
    // into a PC-relative offset
    if (op==13||op==15||op==16||op == 17) arg=arg-(pc+1);
    return;
}

// Function to fetch all instructions and labels from input file
void first_pass(fstream &fptr, int &pc, map<int,int> &pctoline, int &line){
    string ln;
    // Read the input file line by line
    while(getline(fptr,ln)){
        line++;
        // remove comments starting with ';'
        ln=regex_replace(ln,regex(";.*$"), string(""));
        // removing leading and trailing spaces
        strip(ln);
        // skip empty lines
        if (ln.size()==0) continue;
        //map current PC value to the original line number    
        pctoline[pc]=line;
        bool flag=false;
        // i is position of ':' in ln
        int i = 0;
        string templabel;
        for(;i<ln.length();i++){
            if(ln[i]==':'){
                flag = true;
                templabel = ln.substr(0, i);
                // check for correctnes of label name
                if (!isalpha(templabel[0]) || find_if(templabel.begin(), templabel.end(), [](char c)
                                                      { return !(isalnum(c)); }) != templabel.end()){
                    errors[line] += "Error: Label naming rules violated\n";
                    flag = false;
                }
                // check for empty label
                if(templabel == ""){
                    errors[line] += "Error: Empty label detected\n";
                    flag = false;
                }
                // check for duplicate label
                if (labels.count(templabel)){
                    errors[line] += "Error: Duplicate label found\n";
                    flag = false;
                }
                if (flag)
                    labels[templabel] = pc;
                break;
            }
        }
        if (i==ln.length())
            i=-1;

        // pushing only the instruction part of a line
        string temp(ln.begin() + i + 1, ln.end());
        strip(temp);
        if (temp == "")
            continue;
        // splitting temp into mnemonic and operand
        int diff_pos = temp.length();
        for (int i = 0; i < temp.length(); i++){
            if (temp[i] == ' '){
                diff_pos = i;
                break;
            }
        }
        string mnemonic(temp.begin(), temp.begin() + diff_pos), oprnd(temp.begin() + diff_pos, temp.end());
        strip(mnemonic);
        strip(oprnd);
        // Validate mnemonic and operand
        int validatee=1;
        if (opcode.find(mnemonic) == opcode.end()){
            errors[line] += "Error: Mnemonic is wrong\n";
            validatee=0;
        }
        if (validatee && opcode[mnemonic].second == 1 && oprnd == ""){
            errors[line]+="Error: Missing operand\n";
            validatee=0;
        }
        if(validatee&&opcode[mnemonic].second == 0 && oprnd.length()){
            errors[line] += "Error: Unexpected operand present\n";
            validatee=0;
        }
        if(mnemonic=="SET"){
            if(i==-1){
                errors[line] += "No label present but SET is used\n";
            }
            else{
                int arg;
                getArg(oprnd, arg, -1, pc);
                setlabels.insert({templabel, arg});
            }
        }
        else{
            instructions[pc]={mnemonic, oprnd};
            pc++;
        }
    }
}
// Function to validate operands used in instructions
void checkOperands(map<int,int> &pctoline){
    // iterate over all instructions collected during first pass
    for (auto &inst : instructions){
        // extract operand part of the instruction
        string oprnd = inst.second.second;
        // if operand is empty, skip checking
        if(oprnd.empty())
            continue;
        bool labelflag = false;
        // check if operand contains comma (means extra operand)
        bool commaflag = any_of(oprnd.begin(), oprnd.end(),[](char c){ return c == ','; });
        if (commaflag)
            errors[pctoline[inst.first]] += "Error: Extra operand present\n";
        // check if operand starts with alphabet → treat it as label
        if (isalpha(oprnd[0])){
            // verify that the label exists in the label table
            if (!labels.count(oprnd))
                errors[pctoline[inst.first]] += "Error: No such label present!\n";
            labelflag = true;
        }
        // if operand is not a label, validate it as a number
        if (!labelflag){
            // check hexadecimal format (starts with 0x)
            if (oprnd.size() > 2 && oprnd.substr(0,2) == "0x"){
                // validate each hex digit
                for (size_t j = 2; j < oprnd.length(); j++){
                    char d = oprnd[j];
                    bool check = isdigit(d)||(d >= 'a' && d <= 'f')||(d >= 'A' && d <= 'F');
                    if (!check){
                        errors[pctoline[inst.first]] += "Error: Operand not correct\n";
                        break;
                    }
                }
            }
            // check octal format (starts with 0)
            else if (oprnd[0] == '0'){

                // digits must be between 0–7
                for (size_t j = 1; j < oprnd.length(); j++){
                    if (oprnd[j] < '0' || oprnd[j] > '7'){
                        errors[pctoline[inst.first]] += "Error: Operand not correct\n";
                        break;
                    }
                }
            }
            // otherwise treat operand as decimal number
            else{
                // validate decimal digits (allow + or - flag)
                for (char c : oprnd){
                    if (c == '+' || c == '-')
                        continue;
                    if (!isdigit(c)){
                        errors[pctoline[inst.first]] += "Error: Operand not correct\n";
                        break;
                    }
                }
            }
        }
    }
}



// Second pass of the assembler
// This pass converts instructions into machine code
void second_pass(map<int,int> &pctoline){
    // iterate through all instructions using their PC value
    for (int i = 0; i < instructions.size(); i++){
        // get original line number from PC mapping
        int ln = pctoline[i];
        // extract mnemonic and operand from instruction table
        string mnemo = instructions[i].first;
        string oprnd = instructions[i].second;
        // fetch opcode corresponding to the mnemonic
        int opc = opcode[mnemo].first;
        int arg;
        // if instruction requires operand, calculate its value
        if (opcode[mnemo].second)
            getArg(oprnd, arg, opc, i);
        else
            arg = 0;
        // special handling for "data" directive
        // lower 8 bits store opcode and remaining bits store operand
        if (mnemo == "data"){
            opc = arg & 0b11111111;
            arg >>= 8;
        }
        // store final machine instruction as {operand, opcode}
        machinecode.push_back({arg, opc});
    }
}



int main(int a1,char *a2[]){
    // stores instructions with their PC value (mnemonic + operand)
    int line = 0, pc = 0;
    if (a1 != 2){
        cout << "Correct way to use:\n./asm anyname.asm\nwhere anyname.asm is the source file\n";
        return 0;
    }
    string inputFile=a2[1];
    fstream fptr(inputFile);
    opcode_function(opcode);
    // to map line number to pc
    map<int, int> pctoline;
    first_pass(fptr, pc, pctoline, line);;
    checkOperands(pctoline);

    if (!errors.size()){
        second_pass(pctoline);
    }
    // generating the output files
    string basename="";
    for (int i=0;i<inputFile.length();i++){
        if (inputFile[i] == '.'){
            break;
        }
        else
            basename.push_back(inputFile[i]);
    }
    string logfilename=basename + ".log";
    ofstream logfptr(logfilename);
    if (!logfptr){
        cout << "Error in opening log file!\n";
        return 0;
    }
    if (errors.size()){
        logfptr << "Assembly failed due to errors:\n";
        for (auto &&l : errors){
            logfptr<<"line "<<l.first<< " : "<<l.second<<"\n";
        }
        logfptr.close();
    }
    else{
        logfptr << "Compiled successfully"; // write success message to log file
        logfptr.close();
        string objectfilename=basename+".o";
        string listingfilename=basename+".lst";
        ofstream objfil(objectfilename, ios::out | ios::binary);
        ofstream listfptr(listingfilename);
        if (!objfil){
            cout << "Error in opening object code file!\n";
            return 0;
        }
        if (!listfptr){
            cout << "Error in opening listing file!\n";
            return 0;
        }
       // write machine code instructions to object file
        for (auto &&i : machinecode){
            objfil<<instruction_final(i);
        }
        // generate the listing file
        for (int i=0;i<machinecode.size();i++){
            // writing pc in one column
            string pc_8char = itohex(i);
            listfptr << pc_8char << " ";
            // printing instruction and labels
            for (auto &&label : labels){
                if (label.second == i){
                    listfptr <<"         "<< label.first << ":\n";
                    listfptr << pc_8char << " ";
                    break;
                }
            }
             // print machine code instruction
            listfptr << instruction_final(machinecode[i]) << " ";
            // print original assembly instruction
            listfptr << instructions[i].first << " " << instructions[i].second << "\n";
        }
        objfil.close();
        listfptr.close();
    }
    return 0;
}
