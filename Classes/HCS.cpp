#include "HCS.h"

#include <vector>

using namespace std;

string to_string(Null null)
{
    if (null.isGarbage()){
        return "Garbage";}
    else{
        return "null";}
}


string truncDbl(double Double){
    string output = to_string(Double);

    vector<char> charvect(output.begin(), output.end()); 
    vector<char> vectorOutput;

    bool skip = false;
    for (int i = charvect.size() - 1; i >= 0; --i){
        if ((charvect[i] != '0' and charvect[i] != '.') or skip){
            vectorOutput.insert(vectorOutput.begin(), charvect[i]);
            skip = true;
        }
        if (charvect[i] == '.'){
            skip = true;
        }
    }
    string s(vectorOutput.begin(), vectorOutput.end());
    return s;
}

string to_string(Vertex vertex){
    string output;

    return "[" + truncDbl(vertex.getX()) + ", " + truncDbl(vertex.getY()) + ", " + truncDbl(vertex.getZ()) + "]"; 

}

