#include "parser.h"
#include <vector>
#include <string>

using std::vector, std::string, std::to_string;

int parse_brackets(const vector<Token>& token_v, int& pos, int& lb, int& ub){
    if(token_v.at(++pos).type != TOK_LB){
        return 1;
    }
    if(token_v.at(++pos).type != TOK_INT){
        return 1;
    }
    lb = token_v.at(pos).n;
    if(token_v.at(++pos).type != TOK_COMMA){
        return 1;
    }
    if(token_v.at(++pos).type != TOK_INT){
        return 1;
    }
    ub = token_v.at(pos).n;
    if(token_v.at(++pos).type != TOK_RB){
        return 1;
    }

    return 0;
}

int parse_p_i(const vector<Token>& token_v, int& pos, int& p_i){
    /*if(token_v.at(++pos).type != TOK_INT){
        return 1;
    }*/
    p_i = token_v.at(pos).n;

    return 0;
}

Node* parser(const vector<Token>& token_v, int& pos, int level){
    Node* node = nullptr;

    if(level){
        node = parser(token_v, pos, level - 1);
    }
    if(pos < token_v.size() && level == level_map[token_v.at(pos).type]
    && !(node && level <= 1)){
        if(token_v.at(pos).type == TOK_LP){
            node = parser(token_v, ++pos);
            if(pos < token_v.size() && token_v.at(pos).type == TOK_RP){
                ++pos;
                return node;
            }
            else{
                throw std::runtime_error("");
            }
        }
        Node* parent = new Node(node_map[token_v.at(pos).type]);
        parent->arg1 = node;
        if(level){
            if(level == 2 || token_v.at(pos).type == TOK_G
            || token_v.at(pos).type == TOK_F){
                if(parse_brackets(token_v, pos, parent->lb, parent->ub)){
                    throw std::runtime_error("");
                }
            }
            
            parent->arg2 = parser(token_v, ++pos, level);
        }
        else{
            if(token_v.at(pos).type == TOK_P){
                parent->p_i = token_v.at(pos++).n;
            }
            
            parent->arg2 = nullptr;
        }

        return parent;
    }
    else{   //The next token has a higher level.
        return node;
    }
}

string unparser(const Node* node, int parent_level){
    string s;

    if(node){
        TokenType t = tok_map[node->type];
        int level = level_map[t];
        bool paren = (level > parent_level);
        if(paren){
            s+= "(";
        }
        if(node->arg1){
            s += unparser(node->arg1, level);
            s += " ";
        }
        s += string_map[t];
        switch(t){
            case TOK_U: case TOK_R: case TOK_G: case TOK_F:
            s += "[" + to_string(node->lb) + "," + to_string(node->ub) + "]";
            break;
            case TOK_P:
            s += to_string(node->p_i);
            default: break;
        }
        if(node->arg2){
            if(t != TOK_LNOT){
                s += " ";
            }
            s += unparser(node->arg2, level);
        }
        if(paren){
                s += ")";
        }
    }

    return s;
}

Node* node_copy(Node* source){
    Node* node = nullptr;
    if(source){
        node = new Node(*source);
        node->arg1 = node_copy(node->arg1);
        node->arg2 = node_copy(node->arg2);
    }

    return node;
}

void normalize(Node* node){
    if(node){
        Node* left = node->arg1;
        Node* right = node->arg2;
        normalize(left);
        normalize(right);
        switch(NodeType t = node->type){
            case NODE_LOR: case NODE_RA: case NODE_LRA:{
                Node* sub = new Node(NODE_LAND, new Node(NODE_LNOT, right),
                    (t != NODE_LOR) ? left : new Node(NODE_LNOT, left));
                if(t != NODE_LRA){
                    node->type = NODE_LNOT;
                    node->arg1 = nullptr;
                    node->arg2 = sub;
                }
                else{
                    node->type = NODE_LAND;
                    node->arg1 = new Node(NODE_LNOT, sub);
                    node->arg2 = new Node(NODE_LNOT,
                        new Node(NODE_LAND, node_copy(right), new Node(NODE_LNOT, node_copy(left))));
                }
                break;}
                default: break;
            case NODE_F:
                node->type = NODE_U;
                node->arg1 = new Node(NODE_TRUE);
                break;
            case NODE_G:
                node->type = NODE_LNOT;
                node->arg2 = new Node(NODE_U, new Node(NODE_LNOT, right),
                    new Node(NODE_TRUE), node->lb, node->ub);
                break;
            case NODE_R:
                node->type = NODE_LNOT;
                node->arg1 = nullptr;
                node->arg2 = new Node(NODE_U, new Node(NODE_LNOT, right), new Node(NODE_LNOT, left),
                    node->lb, node->ub);
                break;
            case NODE_FALSE:
                node->type = NODE_LNOT;
                node->arg2 = new Node(NODE_TRUE);
                break;
        }
    }
}