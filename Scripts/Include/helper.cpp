#include "helper.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <typeinfo>

using namespace std;


vector<iota> hexstack;

NestedStack tempstack;

bool inPatternList = false;

bool stackEscape = false;

void pop_front(vector<iota>& vec)
{
    vec.erase(vec.begin());
}

void STACKESCAPE(){
    stackEscape = true;
}

string to_string(iota Variant){
    string output;
    if (Variant.index() == 0)
        {
            string String = get<string>(Variant);
            return String;
        } 
    if (Variant.index() == 1)
        {
            double Double = get<double>(Variant);
            return truncDbl(Double);
        } 
    if (Variant.index() == 2)
        {
            Vertex vertex = get<Vertex>(Variant);
            return to_string(vertex);
        } 
    if (Variant.index() == 3)
        {
            Null null = get<Null>(Variant);
            return to_string(null);
        }
    if (Variant.index() == 4)
        {
            return to_string(*get<shared_ptr<NestedStack>>(Variant));
        }
    return "\033[31mMishap!\033[0m";
}

string to_string(const NestedStack& stack)
{
    string output = "[";
    for (size_t i = 0; i < stack.items.size(); ++i) {
        if (i != 0) output += ", ";
        output += to_string(stack.items[i]);
    }
    output += "]";
    return output;
}


bool ichar_equals(char a, char b)
{
    return std::tolower(static_cast<unsigned char>(a)) ==
           std::tolower(static_cast<unsigned char>(b));
}

bool iequals(const std::string& a, const std::string& b)
{
    return a.size() == b.size() &&
           std::equal(a.begin(), a.end(), b.begin(), ichar_equals);
}

void hexthrow(string error){

    cout << "\033[31m" << error << "\033[0m";
}

bool endsWith(const string& fullString, const string& ending) {
    if (ending.size() > fullString.size()) return false;
    return fullString.compare(fullString.size() - ending.size(), ending.size(), ending) == 0;
}

int checkStack(vector<int> stackReqs) {
    if (hexstack.size() < stackReqs.size()) {
        return 1;
    }
    for(int i = 0; i < stackReqs.size(); i++){
        if(hexstack[i].index() != stackReqs[i]){
            if (stackReqs[i] != -1){
                return 2;
            }
        }
    }
    return 0;

}

void push(iota item) {


    hexstack.insert(hexstack.begin(), item);
}
void Garbage(){
    Null garbage = true;
    push(garbage);
}


void showStack() {
    if (hexstack.size() < 1) {
        cout << "[]";
    }
    else if (hexstack.size() <= 10) {

        if (typeid(hexstack[0]) == typeid(vector<double>))
        {
             cout << "[" << to_string(hexstack[0]);// input_variable is of type chosen_type
        } 
        else {
        cout << "[" << to_string(hexstack[0]);

        }
       
        for (int i = 1; i < hexstack.size(); i++)
            cout << ", " << to_string(hexstack[i]);
        cout << "]";
    }
    else {
        cout << "[" << to_string(hexstack[0]);
        for (int i = 1; i < 10; i++)
            cout << ", " << to_string(hexstack[i]);
        cout << "...]";
    }

    cout << ", stack is " << hexstack.size() << " tall";

}
void pop() {
    if (checkStack({-1}) == 1){
        hexthrow("Not Enough Iotas: The stack must be at least 1 tall.");
        Garbage();
        return;
    }
    pop_front(hexstack);
    showStack();
    
}
string removeLastN(string str, int n) {    // no-const
    if (str.length() < n) return "Bad string";
    return str.erase(str.length() - n);
}
