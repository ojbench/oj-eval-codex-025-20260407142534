#include <bits/stdc++.h>
#include "vendor/ppca/lang.h"
#include "vendor/ppca/visitor.h"
using namespace std;

class Length : public Visitor<int> {
 public:
  int visitProgram(Program *node) override {
    int l = 0;
    for (auto func : node->body) l += visitFunctionDeclaration(func);
    return l;
  }
  int visitFunctionDeclaration(FunctionDeclaration *node) override {
    return visitStatement(node->body);
  }
  int visitExpressionStatement(ExpressionStatement *node) override {
    return visitExpression(node->expr) + 1;
  }
  int visitSetStatement(SetStatement *node) override {
    return visitExpression(node->value) + 1;
  }
  int visitIfStatement(IfStatement *node) override {
    return visitExpression(node->condition) + visitStatement(node->body) + 1;
  }
  int visitForStatement(ForStatement *node) override {
    return visitStatement(node->body) + visitExpression(node->test) + visitStatement(node->update) + visitStatement(node->body) + 1;
  }
  int visitBlockStatement(BlockStatement *node) override {
    int l = 0;
    for (auto stmt : node->body) l += visitStatement(stmt);
    return l;
  }
  int visitReturnStatement(ReturnStatement *node) override { return 1; }
  int visitIntegerLiteral(IntegerLiteral *node) override { return 1; }
  int visitVariable(Variable *node) override { return 1; }
  int visitCallExpression(CallExpression *node) override {
    int l = 1;
    for (auto expr : node->args) l += visitExpression(expr);
    return l;
  }
};

int getLength(Program *p) { return Length().visitProgram(p); }

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Program *prog1 = scanProgram(cin);
    Program *prog2 = scanProgram(cin);
    string input; int c; while ((c = cin.get()) != EOF) input += char(c);
    istringstream iss(input); ostringstream oss;
    prog1->eval(1000000, iss, oss);
    int len1 = getLength(prog1), len2 = getLength(prog2);
    int diff = abs(len1 - len2);
    if (diff < 20) cout << fixed << setprecision(6) << (0.5 + 0.5 * (1.0 - diff / 20.0)) << '\n';
    else cout << fixed << setprecision(6) << 0.5 << '\n';
    return 0;
}
