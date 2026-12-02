#pragma once

#include <memory>
#include <string>
#include <variant>
#include <vector>

#include <HCS.h>

/////////////////////////////////
//                             //
//         Global Vars         //  
//                             //
/////////////////////////////////

struct NestedStack;

using iota = std::variant<std::string, double, Vertex, Null, std::shared_ptr<NestedStack>>;

struct NestedStack {
    std::vector<iota> items;
};

extern std::vector<iota> hexstack;

extern NestedStack tempstack;

extern bool inPatternList;

extern bool stackEscape;

void pop_front(std::vector<iota>& vec);
void STACKESCAPE();
std::string to_string(iota Variant);
std::string to_string(const NestedStack& stack);
bool ichar_equals(char a, char b);
bool iequals(const std::string& a, const std::string& b);
void hexthrow(std::string error);
bool endsWith(const std::string& fullString, const std::string& ending);
int checkStack(std::vector<int> stackReqs);
void push(iota item);
void Garbage();
void showStack();
void pop();
std::string removeLastN(std::string str, int n);