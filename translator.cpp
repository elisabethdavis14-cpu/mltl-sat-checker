#include "translator.h"
#include "lexer.h"
#include "parser.h"
#include <set>
#include <vector>
#include <string>
#include <queue>
#include <iostream>
#include <fstream>

using std::vector, std::string, std::to_string, std::endl;

int marker(Node* node, int count = 0, int alb = 0, int aub = 0){
    if(node && node->type != NODE_TRUE){
        node->alb = alb;
        node->aub = aub;
        bool u;
        if((u = (node->type == NODE_U))){
            alb += node->lb;
            aub += node->ub;
        }
        count = marker(node->arg2, count, alb, aub);
        count = marker(node->arg1, count, alb, aub - u);
        if(node->type != NODE_P){
            node->p_i = count++;
        }
    }

    return count;
}

string node_name(Node* node, int j){
    string s = "";

    if(node){
        if(node->type == NODE_TRUE){
            s += " true";
        }
        else{
            s += string(" ") + (node->type == NODE_P ? "p" : "t") + "_" + to_string(node->p_i)
            + "_" + to_string(j);
        }
    }

    return s;
}

void asserter(Node* node, std::set<std::pair<int, int>>& p_set,
std::set<std::pair<int, int>>& t_set, vector<string>& assertion, bool root = true){
    if(node){
        bool p = (node->type == NODE_P);
        bool t = (node->type == NODE_TRUE);
        if(root){
            if(t){
                assertion.push_back("(assert true)");
            }
            if(p){
                assertion.push_back(string("(assert p_") + to_string(node->p_i) + "_0)");
            }
        }
        if(!t){
            for(int j = node->alb; j <= node->aub; ++j){
                (p ? p_set : t_set).insert({node->p_i, j});
                if(!p && !(node->type == NODE_U && node->alb > node-> aub)){
                    int paren = 1;
                    assertion.push_back("");
                    assertion.back() += "(assert ";
                    if(!root){
                        assertion.back() += "(=" + node_name(node, j);
                        ++paren;
                    }
                    if(node->type != NODE_U){
                        assertion.back() += string(" (") + (node->type == NODE_LNOT ? "not" : "and")
                            + node_name(node->arg1, j) + node_name(node->arg2, j);
                        ++paren;
                    }
                    else{
                        int i;
                        for(i = node->lb; i < node->ub; ++i){
                            assertion.back() += " (or " + node_name(node->arg2, j + i)
                                + " (and " + node_name(node->arg1, j + i);
                            paren += 2;
                        }
                        assertion.back() += node_name(node->arg2, j + i);
                    }
                    assertion.back() += string(paren, ')');
                }

            }
        }
    }
}

void writer(const std::set<std::pair<int, int>>& p_set, const std::set<std::pair<int, int>>& t_set,
    const vector<string>& assertion, std::ostream& outfile){
        for(auto [i, j] : p_set){
            outfile << "(declare-const p_" << i << "_" << j << " Bool)" << endl;
        }
        for(auto [i, j] : t_set){
            outfile << "(declare-const t_" << i << "_" << j << " Bool)" << endl;
        }
        outfile << endl;
        for(int i = 0; i < assertion.size(); ++i){
            outfile << assertion.at(i) << endl;
        }
        outfile << endl;
        outfile << "(check-sat)" << endl;

        return;
}

void translator(Node* node, std::ostream& outfile){
    std::set<std::pair<int, int>> p_set;
    std::set<std::pair<int, int>> t_set;
    vector<string> assertion;

    marker(node);
    asserter(node, p_set, t_set, assertion);
    std::queue<Node*> q;
    q.push(node->arg1);
    q.push(node->arg2);
    while(!q.empty()){
        if(q.front()){
            asserter(q.front(), p_set, t_set, assertion, false);
            q.push(q.front()->arg1);
            q.push(q.front()->arg2);
        }
        q.pop();
    }

    writer(p_set, t_set, assertion, outfile);

    return;
}