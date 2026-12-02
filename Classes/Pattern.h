#pragma once
#include <functional>
#include <string>
#include <vector>
#include <map>

using namespace std;

class Pattern
{
public:
  // Construction
  Pattern(string name, function<void(void)> function, string draw_string, string description) : name_(name), function_(function), draw_string_(draw_string), description_(description) {}

  // Getters
  function<void(void)> getFunction() const {return function_;}
  string getName() const {return name_;}
  string getDrawString() const {return draw_string_;}
  string getDescription() const {return description_;}

private:
  string name_;
  function<void(void)> function_;
  string draw_string_;
  string description_;
};

class Hexbook
{
public:

    Hexbook(vector<Pattern> book) : book_() {
        map<string, Pattern> setMap;
        for(auto i: book){
            setMap.insert({i.getName(), i});
        }
        book_ = setMap;
    }

    Pattern lookupPattern(const string& lookup) const {
        const auto pattern = book_.find(lookup);
        if (pattern != book_.end()) {
            return pattern->second;
        }
        return Pattern{"ERROR", []() {}, "", ""};
    }

private:
    
    map<string, Pattern> book_;


};