#pragma once
#include "token.h"
#include <vector>
#include <string>
#include <utility>
using namespace std;

// Forward declarations
struct Expr;
struct Stmt;

// ======================== Expression Nodes ========================

struct Expr { virtual ~Expr() = default; };

struct NumberLiteral : Expr { double value; };
struct StringLiteral : Expr { string value; };
struct BoolLiteral : Expr { bool value; };
struct NullLiteral : Expr {};
struct Identifier : Expr { string name; };

struct BinaryExpr : Expr {
    Expr* left;
    TokenType op;
    Expr* right;
};

struct UnaryExpr : Expr {
    TokenType op;
    Expr* operand;
    bool prefix;
};

struct TernaryExpr : Expr {
    Expr* condition;
    Expr* consequent;
    Expr* alternate;
};

struct CallExpr : Expr {
    Expr* callee;
    vector<Expr*> args;
    vector<string> namedArgs;  // parallel to args, "" if positional
};

struct MemberExpr : Expr {
    Expr* object;
    string property;
    bool optional;
};

struct IndexExpr : Expr {
    Expr* object;
    Expr* index;
    bool optional;
};

struct ArrayLiteral : Expr { vector<Expr*> elements; };

struct ObjectLiteral : Expr {
    vector<pair<string, Expr*>> properties;
};

struct ArrowFunction : Expr {
    vector<string> params;
    vector<Expr*> defaultValues;  // nullptr if no default
    Expr* body;                   // expression body
    vector<Stmt*> bodyBlock;      // block body
    bool hasBlockBody;
};

struct SpreadExpr : Expr { Expr* argument; };
struct ThisExpr : Expr {};
struct SuperExpr : Expr { string method; };
struct RangeExpr : Expr { Expr* start; Expr* end; };

// ======================== Statement Nodes ========================

struct Stmt { virtual ~Stmt() = default; };

struct VarDecl : Stmt {
    string name;
    Expr* initializer;
    bool isConst;
};

struct Assignment : Stmt {
    Expr* target;  // Identifier, MemberExpr, or IndexExpr
    TokenType op;
    Expr* value;
};

struct FuncDecl : Stmt {
    string name;
    vector<string> params;
    vector<Expr*> defaultValues;
    vector<Stmt*> body;
};

struct ReturnStmt : Stmt { Expr* value; };

struct IfStmt : Stmt {
    Expr* condition;
    vector<Stmt*> thenBranch;
    vector<pair<Expr*, vector<Stmt*>>> elseIfBranches;
    vector<Stmt*> elseBranch;
};

struct WhileStmt : Stmt {
    Expr* condition;
    vector<Stmt*> body;
};

struct ForStmt : Stmt {
    Stmt* init;
    Expr* condition;
    Stmt* update;
    vector<Stmt*> body;
};

struct ForInStmt : Stmt {
    string variable;
    Expr* iterable;
    vector<Stmt*> body;
};

struct BreakStmt : Stmt {};
struct ContinueStmt : Stmt {};

struct BlockStmt : Stmt { vector<Stmt*> statements; };

struct ClassDecl : Stmt {
    string name;
    string parent;
    vector<FuncDecl*> methods;
};

struct TryCatchStmt : Stmt {
    vector<Stmt*> tryBlock;
    string catchVar;
    vector<Stmt*> catchBlock;
};

struct ThrowStmt : Stmt { Expr* value; };

struct SwitchStmt : Stmt {
    Expr* value;
    vector<pair<vector<Expr*>, vector<Stmt*>>> cases;
    vector<Stmt*> defaultCase;
};

struct ExprStmt : Stmt { Expr* expression; };
