#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include <unordered_map>

enum NodeType{
    NODE_P,
    NODE_LNOT,
    NODE_LAND,
    NODE_LOR,
    NODE_RA,
    NODE_LRA,
    NODE_U,
    NODE_R,
    NODE_G,
    NODE_F,
    NODE_TRUE,
    NODE_FALSE,
};

inline std::unordered_map<TokenType, int> level_map = {
    {TOK_P, 0},
    {TOK_LP, 0},
    {TOK_LNOT, 1},
    {TOK_LAND, 3},
    {TOK_LOR, 5},
    {TOK_RA, 6},
    {TOK_LRA, 7},
    {TOK_U, 2},
    {TOK_R, 2},
    {TOK_G, 1},
    {TOK_F, 1},
    {TOK_TRUE, 0},
    {TOK_FALSE, 0},
};

inline std::unordered_map<TokenType, NodeType> node_map = {
    {TOK_P, NODE_P},
    {TOK_LNOT, NODE_LNOT},
    {TOK_LAND, NODE_LAND},
    {TOK_LOR, NODE_LOR},
    {TOK_RA, NODE_RA},
    {TOK_LRA, NODE_LRA},
    {TOK_U, NODE_U},
    {TOK_R, NODE_R},
    {TOK_G, NODE_G},
    {TOK_F, NODE_F},
    {TOK_TRUE, NODE_TRUE},
    {TOK_FALSE, NODE_FALSE},
};

inline std::unordered_map<NodeType, TokenType> tok_map = {
    {NODE_P, TOK_P},
    {NODE_LNOT, TOK_LNOT},
    {NODE_LAND, TOK_LAND},
    {NODE_LOR, TOK_LOR},
    {NODE_RA, TOK_RA},
    {NODE_LRA, TOK_LRA},
    {NODE_U, TOK_U},
    {NODE_R, TOK_R},
    {NODE_G, TOK_G},
    {NODE_F, TOK_F},
    {NODE_TRUE, TOK_TRUE},
    {NODE_FALSE, TOK_FALSE},
};

inline std::unordered_map<TokenType, std::string> string_map = {
    {TOK_P, "p"},
    {TOK_LNOT, "!"},
    {TOK_LAND, "&"},
    {TOK_LOR, "|"},
    {TOK_RA, "->"},
    {TOK_LRA, "<->"},
    {TOK_U, "U"},
    {TOK_R, "R"},
    {TOK_G, "G"},
    {TOK_F, "F"},
    {TOK_TRUE, "t"},
    {TOK_FALSE, "f"},
};

struct Node{
    NodeType type;
    Node* arg2 = nullptr;
    Node* arg1 = nullptr;
    int lb;
    int ub;
    int p_i;
    int alb;
    int aub;
    
    Node(NodeType type, Node* arg2 = nullptr, Node* arg1 = nullptr, int lb = 0, int ub = 0)
        : type(type), arg2(arg2), arg1(arg1), lb(lb), ub(ub), p_i(0) {}

    ~Node() {
        delete arg1;
        delete arg2;
    }
};



Node* parser(const std::vector<Token>& token_v, int& pos, int level = 7);
std::string unparser(const Node* node, int parent_level = 7);
void normalize(Node* node);

#endif