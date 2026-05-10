#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <chrono>
#include <cstdio>
#include <cstring>

#include "lexer.h"
#include "parser.h"
#include "translator.h"

using std::cout, std::endl;
using std::string, std::vector;
using namespace std::chrono;

vector<string> read_file(const string& filename){
    std::ifstream input_file(filename);
    vector<string> v;

    if(!input_file.is_open()){
        std::cerr << "Error: could not open file " << filename << endl;
        return v;
    }

    string line;
    while(std::getline(input_file, line)){
        v.push_back(line);
    }

    input_file.close();

    return v;
}

int main(int argc, char** argv){
    if(argc < 2){
        std::cerr << "Usage: " << argv[0] << " <filename>" << endl;
        return 1;
    }

    auto line_v = read_file(argv[1]);
    if(line_v.empty()){
        return 1;
    }

    /*string base_name = string(argv[1]);
    if(base_name.rfind('.') != std::string::npos){
        base_name = base_name.substr(0, base_name.rfind('.'));
    }*/
    system("mkdir -p output");
    string base_name = "output/out";

    for(int i = 0; i < line_v.size(); ++i){
        auto trans_start = high_resolution_clock::now();
        try{
            int pos = 0;
            vector<Token> formula = lexer(line_v.at(i));
            Node* ast = parser(formula, pos);
            if(pos != formula.size()){
                throw std::runtime_error("");
            }
            normalize(ast);
            //cout << unparser(ast) << endl;
            string filename = base_name + std::to_string(i + 1) + ".smt2";
            std::ofstream outfile(filename);
            translator(ast, outfile);
            outfile.close();
            delete ast;
            auto trans_stop = high_resolution_clock::now();
            //cout << "line " << i + 1 << ":\t" << std::flush;
            auto solve_start = high_resolution_clock::now();
            FILE* pipe = popen(("z3 " + filename).c_str(), "r");
            char result[16];
            fgets(result, sizeof(result), pipe);
            pclose(pipe);
            auto solve_stop = high_resolution_clock::now();
            result[strcspn(result, "\n")] = 0;
            cout << result;
            cout << "\t\t" << duration_cast<milliseconds>(trans_stop - trans_start).count();
            cout << "\t\t" << duration_cast<milliseconds>(solve_stop - solve_start).count() << endl;
            
        }
        catch(const std::runtime_error&){
            cout << "Invalid formula on line " << i + 1 << "." << endl;
        }
    }

    

    return 0;
}
