#include "lexer.h"
#include <string>
#include <vector>
#include <cctype>

using std::string, std::vector;

vector<Token> lexer(const string& line){
    auto N = line.size();
    vector<Token> v;

    for(int i = 0; i < N; ++ i){
        Token t;
        auto c = line.at(i);
        if(std::isspace(c)){
            continue;
        } 
        if(std::isdigit(c)){
            t.type = TOK_INT;
            t.n = c - '0';
            while(i + 1 < N && isdigit(c=line.at(i + 1))){
                ++i;
                t.n = t.n*10 + c - '0';
            }
        }
        else{
            switch (c){
                case '(':   t.type = TOK_LP;    break;
                case ')':	t.type = TOK_RP;	break;
                case '[':	t.type = TOK_LB;	break;
                case ']':	t.type = TOK_RB;	break;
                case ',':	t.type = TOK_COMMA;	break;
                case '!':	t.type = TOK_LNOT;	break;
                case '&':	t.type = TOK_LAND;
                    if(i + 1 < N && line.at(i + 1) == '&'){
                        ++i;
                    }
                    break;
                case '|':	t.type = TOK_LOR;
                    if(i + 1 < N && line.at(i + 1) == '|'){
                        ++i;
                    }
                	break;
                case 'U':	t.type = TOK_U;	    break;
                case 'R':	t.type = TOK_R;	    break;
                case 'G':	t.type = TOK_G; 	break;
                case 'F':	t.type = TOK_F;	    break;
                case '-':	
                    if(line.at(i + 1) == '>'){
                        ++i;
                        t.type = TOK_RA;
                    }
                    break;
                case 'p':   case 'a':	t.type = TOK_P;
                    if(isdigit(line.at(i + 1))){
                        t.type = TOK_P;
                        t.n = 0;
                        while(i + 1 < N && isdigit(c=line.at(i + 1))){
                            ++i;
                            t.n = t.n*10 + c - '0';
                        }
                        
                    }
                    break;
                case 't':
                    t.type = TOK_TRUE;
                    if(i + 1 < N && line.at(i + 1) == 't'){
                        ++i;
                    }
                    else if(i + 3 < N && line.at(i +1) == 'r'
                    && line.at(i + 2) == 'u' && line.at(i + 3) == 'e'){
                        i += 3;
                    }
                    break;
                case 'f':
                t.type = TOK_FALSE;
                if(i + 1 < N && line.at(i + 1) == 'f'){
                    ++i;
                }
                else if(i + 4 < N && line.at(i +1) == 'a'
                && line.at(i + 2) == 'l' && line.at(i + 3) == 's'
                && line.at(i + 4) == 'e'){
                        i += 4;
                    }
                break;
                }
            }
        v.push_back(t);
    }

    return v;
}