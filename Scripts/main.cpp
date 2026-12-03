

////////////////////////////////////
//                                //
//             HexLine:           //  
//Hexcasting for the command line!//
//                                //
////////////////////////////////////
#include <iostream>
#include <cctype>      // std::tolower
#include <algorithm>   // std::equal
#include <string_view> // std::string_view
#include <functional>
#include <map>
#include <string>
#include <list>
#include <vector>
#include <variant>
#include <math.h>
#include <HCS.h>
#include <Pattern.h>
#include <hexPatterns.h>
#include <helper.h>
#include "ascii_art.h"

#define _USE_MATH_DEFINES

using namespace std;

/////////////////////////////////
//                             //
//      Running Patterns       //  
//                             //
/////////////////////////////////
void evalString(string input, bool metaEval){
    
    if (!input.empty()){
                //check for system commands
                if (endsWith(input, "##" ) and !metaEval){
                    hexthrow("Invalid Pattern: The pattern inputed is not associated with any action.");
                    Garbage();
                }
                else if (lookupPattern(input).getName() != "ERROR") {
                    lookupPattern(input).getFunction()();
                } 
                else if (endsWith(input, " Help")) {
                    string newInput = removeLastN(input, 5);
                    if (lookupPattern(newInput).getName() != "ERROR") {
                        cout << newInput << ": " << lookupPattern(newInput).getDescription();
                    } 
                    else {
                        hexthrow("Unknown Pattern: I know of no such pattern to explain.");
                    }
                }
                else {
                    hexthrow("Invalid Pattern: The pattern inputed is not associated with any action.");
                    Garbage();
                }
                
                cout << "\n";
        }
}
/////////////////////////////////
//                             //
//          Main Loop          //  
//                             //
/////////////////////////////////
int main() {    

    string input;
    cout << hexxyTitle;
    cout << "Hexline for the Command line!\n";
    cout << "use Charon to exit, Use <Pattern> Help for help\n";
    while (true) {
        if (inPatternList)
        {cout << "\033[36m; ";}
        else
        {cout << "\033[0m; ";}
        if (!getline(cin, input)) {
            break;
        }
        if (input == "Charon") {
            break;
        }

        //in pattern list:


        
        /*
        if (inPatternList){
            //Check for spectial cases (reading from item and numbers)
            if (input == "{Number P}"){ tempstack.items.push_back(NumericalRfln(1));}
            else if(input == "{Number M}"){ tempstack.items.push_back(NumericalRfln(-1));}
            else if (input == "{Numerical Rfln P}"){ tempstack.items.push_back(NumericalRfln(1));}
            else if(input == "{Numerical Rfln M}"){ tempstack.items.push_back(NumericalRfln(-1));}
            else if(input == "}"){Retrospection();}
            else{ tempstack.items.push_back(input);}
        }

        //out pattern list:
        else*/
        evalString(input, false);
        
    }
} 