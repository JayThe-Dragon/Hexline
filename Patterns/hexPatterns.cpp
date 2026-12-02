#include <iostream>
#include <Pattern.h>
#include <helper.h>


using namespace std;

void nonPattern(){
    hexthrow("Invalid Pattern: The pattern inputed is not associated with any action.");
    Garbage();
}
void nonImplemented(){
    hexthrow("This pattern is not implemented yet.");
}






/////////////////////////////////
//                             //
//         Patterns            //  
//                             //
/////////////////////////////////


double NumericalRfln(int mult){
    string input;
    string check = "aqwed";

    cout << "Input hexstring (a q w e d): ";

    getline(cin, input);
    
    int flag = 0;



    // Check each character in the string
    for (int i = 0; input[i] != '\0'; i++) {
        if ((unsigned char)input[i] < 97) {
            flag = 1;
            break;
        }
        if ((unsigned char)input[i] > 122) {
            flag = 1;
            break;
        }
        if(check.find_first_of(input[i]) == string::npos) {
            flag = 1;
            break;
        }
            
    }
    if (flag == 1) {
        hexthrow("ERR: input must only cantain a, q, w, e, or d");
        return -1;
    }

    double value = 0;

    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] == 'a') {
            value*=2;
        }
        if (input[i] == 'q') {
            value+=5;
        }
        if (input[i] == 'w') {
            value+=1;
        }
        if (input[i] == 'e') {
            value+=10;
        }
        if (input[i] == 'd') {
            value/=2;
        }
    }
    return (value * mult);

}

Hexbook hexbook({   
            //Other
            {"<Pattern>", [](){}, "","The pattern you want to get help with, not <Pattern>"},
            //Stack
            { "Vector Rfln +X", [](){
                push(Vertex {1, 0, 0});
                showStack();
                },"","(-> vector): Pushes [1, 0, 0] to the stack"
            },
            { "Vector Rfln -X", [](){
                push(Vertex {-1, 0, 0});
                showStack();
                },"","(-> vector): Pushes [-1, 0, 0] to the stack"
            },
            { "Vector Rfln +Y", [](){
                push(Vertex {0, 1, 0});
                showStack();
                }, "","(-> vector): Pushes [0, 1, 0] to the stack"
            },
            { "Vector Rfln -Y", [](){
                push(Vertex {0, -1, 0});
                showStack();
                },"","(-> vector): pushes [0, -1, 0] to the stack"
            },
            { "Vector Rfln +Z",[](){
                push(Vertex {0, 0, 1});
                showStack();
                },"","(-> vector): Pushes [0, 0, 1] to the stack"
            },
            { "Vector Rfln -Z", [](){
                push(Vertex {0, 0, -1});
                showStack();
                },"","(-> vector): Pushes [0, 0, -1] to the stack"
            },
            { "Circles Rfln",[](){
                push(2 * M_PI);
                showStack();
                },"", "(-> num) Pushes 2PI to the stack"
            },
            { "Arcs Rfln",[](){
                push(M_PI);
                showStack();
                },"", "(-> num) Pushes PI to the stack"
            },
            { "Eulers Rfln",[](){
                const double EulerConstant = std::exp(1.0);
                push(EulerConstant);
                showStack();
                },"", "(-> num) Pushes e to the stack"
            },
            { "Nullary Rfln", [](){
                Null null = false;
                push(null);
                showStack();
                },"","(-> influence) Pushes null to the stack"
            },
            { "Novices Gmbt", pop, "wa", "(any ->): Removes the top of the stack"},
            { "Stack", showStack, "", "Prints the stack"},\
            { "Jesters Gmbt",[]() {
                if (checkStack({-1, -1}) == 1){
                    hexthrow("Not Enough Iotas: The stack must be at least 2 tall.");
                    Garbage();
                    Garbage();
                    return;
                }
                iota top = hexstack.front();
                pop_front(hexstack);
                iota second = hexstack.front();
                pop_front(hexstack);
                push(top);
                push(second);
                showStack();
                },"", "(any, any -> any, any) Swaps the top two iotas of the stack."
            },
            { "Fishermans Gmbt",[]() {
                if (checkStack({1}) == 1){
                    hexthrow("Not Enough Iotas: The stack must be at least 1 tall.");
                    Garbage();
                    return;
                }
                if (checkStack({1}) == 2){
                    hexthrow("Incorrect Iota: Index 1 of the stack must be a number");
                    pop_front(hexstack);
                    Garbage();
                    return;
                } 
                double index = get<double>(hexstack.front());
                pop_front(hexstack);
                if (trunc(index) != index){
                    hexthrow("Incorrect Iota: Index 1 of the stack must be a integer.");
                    Garbage();
                    return;
                }
                if (hexstack.size() < index - 1){
                    hexthrow("Not Enough Iotas: The stack must be at least" + to_string(index - 1) + "tall.");
                    for(int i; i <= index; i++)
                        Garbage();
                    return;
                }
                iota iota = hexstack[index];
                hexstack.erase(hexstack.begin() + index);
                push(iota);
                showStack();
                },"", "(num -> any) Grabs the element in the stack indexed by the number and brings it to the top."
            },
            { "Rotation Gmbt", []() {
                if (checkStack({-1,-1,-1}) == 1){
                    hexthrow("Not Enough Iotas: The stack must be at least 3 tall.");
                    Garbage();
                    return;
                }
                double index = 2;
                iota iota = hexstack[index];
                hexstack.erase(hexstack.begin() + index);
                push(iota);
                showStack();
                },"","(any, any, any → any, any, any) Yanks the iota third from the top of the stack to the top. [0, 1, 2] becomes [1, 2, 0]."
            },
            { "Rotation Gmbt II",nonImplemented,"", "(any, any, any → any, any, any) Yanks the top iota to the third position. [0, 1, 2] becomes [2, 0, 1]."},//TODO This
            { "Gemini Dcmp",[](){
                if (checkStack({-1}) == 1){
                    hexthrow("Not Enough Iotas: The stack must be at least 1 tall.");
                    Garbage();
                    return;
                }
                iota iota = hexstack[0];
                push(iota);
                showStack();
                },"", "(any → any, any) Duplicates the top iota of the stack."
            },
            { "Prospectors Gmbt",[](){
                iota iota = hexstack[hexstack.size() - 2];
                push(iota);
                showStack();
                },"", "(any, any → any, any, any) Copy the second-to-last iota of the stack to the top. [0, 1] becomes [0, 1, 0]."
            },
            { "Undertakers Gmbt",[](){
                if (checkStack({-1}) == 1){
                    hexthrow("Not Enough Iotas: The stack must be at least 1 tall.");
                    Garbage();
                    return;
                }
                iota iota1 = hexstack[0];
                pop_front(hexstack);
                iota iota2 = hexstack[0];
                pop_front(hexstack);
                push(iota1);
                push(iota2);
                showStack();
                } ,"","(any, any → any, any, any) Copy the top iota of the stack, then put it under the second iota. [0, 1] becomes [1, 0, 1]."
            },
            { "Gemini Gmbt",[](){
                if (checkStack({1, -1}) == 1){
                    hexthrow("Not Enough Iotas: The stack must be at least 1 tall.");
                    Garbage();
                    return;
                }
                
                if (checkStack({1, -1}) == 2){
                    hexthrow("Incorrect Iota: Index 1 of the stack must be a number");
                    pop_front(hexstack);
                    Garbage();
                    return;
                }
                
                double index = get<double>(hexstack.front());
                
                pop_front(hexstack);
                if (trunc(index) != index){
                    hexthrow("Incorrect Iota: Index 1 of the stack must be a integer.");
                    Garbage();
                    return;
                }

                iota iota = hexstack[0];

                for(int i; i <= index; i++)
                    push(iota);
                showStack();

                },"", "(any, number → many) Removes the number at the top of the stack, then copies the top iota of the stack that number of times. (A count of 2 results in two of the iota on the stack, not three.)"
            },
            { "Dioscuri Gmbt",
            [](){
                if (checkStack({-1, -1}) == 1){
                    hexthrow("Not Enough Iotas: The stack must be at least 3 tall.");
                    Garbage();
                    return;
                }
                iota iota1 = hexstack[0];
                iota iota2 = hexstack[1];
                push(iota1);
                push(iota2);
                showStack();
                },"", "(any, any → any, any, any, any) Copy the top two iotas of the stack. [0, 1] becomes [0, 1, 0, 1]."
            },
            { "Flocks Rfln",[](){
                double index = hexstack.size();
                push(index);
                showStack();
                },"", "(→ number) Pushes the size of the stack as a number to the top of the stack. \n(For example, a stack of [0, 1] will become [0, 1, 2].)"
            },
            { "Fishermans Gmbt II",[]() {
                if (checkStack({1}) == 1){
                    hexthrow("Not Enough Iotas: The stack must be at least 1 tall.");
                    Garbage();
                    return;
                }
                if (checkStack({1}) == 2){
                    hexthrow("Incorrect Iota: Index 1 of the stack must be a number");
                    pop_front(hexstack);
                    Garbage();
                    return;
                }
                
                double index = get<double>(hexstack.front());
                pop_front(hexstack);
                if (trunc(index) != index){
                    hexthrow("Incorrect Iota: Index 1 of the stack must be a integer.");
                    Garbage();
                    return;
                }
                if (hexstack.size() < index - 1){
                    hexthrow("Not Enough Iotas: The stack must be at least" + to_string(index - 1) + "tall.");
                    for(int i; i <= index; i++)
                        Garbage();
                    return;
                }
                iota iota = hexstack[index];
                push(iota);
                showStack();
                },"", "(number → any) Like Fishermans Gmbt, but instead of moving the iota, copies it."
            },
            { "Bookkeepers Gmbt", [](){
                string input;
                string check = "10";

                cout << "Input binary # (1 0): ";

                getline(cin, input);
                
                int flag = 0;

                // Check each character in the string
                for (int i = 0; input[i] != '\0'; i++) {
                    if(check.find_first_of(input[i]) == string::npos) {
                        flag = 1;
                        break;
                    }
                        
                }
                if (flag == 1) {
                    hexthrow("ERR: input must only cantain 1, or 0");
                    return;
                }


                for (int i = 0; input[i] != '\0'; i++) {
                    if (input[i] == '0') {
                        hexstack.erase(hexstack.begin() + i);
                    }

                }
                showStack();

                },"","(many → many) An infinite family of actions that keep or remove elements at the top of the stack based on the sequence of dips and lines.\nTyping with 0s and 1s, a 0 keeps a iota and a 1 one removes it."
            },//TODO: below
            
            //Constants

            //Math

            //Meta 
            { "Charons Gmbt", [](){}, "", "Halts the hex (exits)"},
                //Patterns as Iotas
            { "{",[](){
                inPatternList = true;
                },"","Starts a pattern list"
            },
            { "}",[](){
                inPatternList = false;
                push(make_shared<NestedStack>(tempstack));
                tempstack = {};
                cout << "\033[0m";
                showStack();
                cout << "\n";
                },"", "Stops a pattern list, pushing to the stack"
            },
            { "{}",nonImplemented,"", "Pushes the next pattern to the stack"},
            { "\\",nonImplemented,"", "Removes the last pattern from the list currently being written to"},
            { "[]",nonImplemented,"", "like {}, but works inside a pattern list evaluation"},

            //Numbers
            
            { "Numerical Rfln -", [](){
                    
                push(NumericalRfln(-1));
                showStack();    
                },"","( -> num) Pushes a negitive number to the stack, use Numbers Help for more info"  
            },
            { "Numerical Rfln +", [](){
                push(NumericalRfln(1));
                showStack();
                },"","( -> num) Pushes a positive number to the stack, use Numbers Help for more info"
            },
            { "Numbers", nonPattern, "", "Uses a string of a, q, w, e, and d to create a number\na: mult by 2\nq: add 5\nw: add one\ne: add 10\nd: divide by 2\nThe number starts at 0 and is change by the string to get the output number"},
            
            //Implement
            { "Swindlers Gmbt",nonImplemented,"", "[[NOT SUPPORTED AT THE MOMENT, I HAVE NO IDEA HOW TO MAKE THIS]](many, number → many) Rearranges the top elements of the stack based on the given numerical code, which is the index of the permutation wanted.\nAlthough I can\'t pretend to know the mathematics behind calculating this permutation code, I have managed to dig up an extensive chart of them, enumerating all permutations of up to six elements.\nIf I wish to do further study, the key word is \"Lehmer Code.\"\nTable of Codes"},
            { "Additive Dstl",nonImplemented,"", "(num|vec, num|vec → num|vec) Perform addition. \nAs such:\nWith two numbers at the top of the stack, combines them into their sum.\nWith a number and a vector, removes the number from the stack and adds it to each element of the vector.\nWith two vectors, combines them by summing corresponding components into a new vector (i.e. (1, 2, 3) + (0, 4, -1) = (1, 6, 2))."},
            { "Subtractive Dstl",nonImplemented,"", "(num|vec, num|vec → num|vec) Perform subtraction. \nAs such:\nWith two numbers at the top of the stack, combines them into their difference.\nWith a number and a vector, removes the number from the stack and subtracts it from each element of the vector.\nWith two vectors, combines them by subtracting each component.\nIn all cases, the top of the stack or its components are subtracted from the second-from-the-top."},
            { "Multiplicative Dstl",nonImplemented,"", "(num|vec, num|vec → num|vec) Perform multiplication or the dot product.\nAs such:\nWith two numbers, combines them into their product.\nWith a number and a vector, removes the number from the stack and multiplies each component of the vector by that number.\nWith two vectors, combines them into their dot product."},
            { "Division Dstl",nonImplemented,"", "(num|vec, num|vec → num|vec) Perform division or the cross product.\nAs such:\nWith two numbers, combines them into their quotient.\nWith a number and a vector, removes the number and divides each element of the vector by it.\nWith two vectors, combines them into their cross product.\nIn the first and second cases, the second-from-the-top of the stack is divided by the top of the stack.\nWARNING: Never divide by zero!"},
            { "Length Prfn",nonImplemented,"", "(num|vec → number) Compute the absolute value or length.\nReplaces a number with its absolute value, or a vector with its length."},
            { "Power Dstl",nonImplemented,"", "(num|vec, num|vec → num|vec) Perform exponentiation or vector projection.\nWith two numbers, combines them by raising the first to the power of the second.\nWith a number and a vector, removes the number and raises each component of the vector to the number\'s power.\nWith two vectors, combines them into the vector projection of the second-from-the-top onto the top of the stack.\nIn the first and second cases, the first argument or its components are the base, and the second argument or its components are the exponent."},
            { "Floor Prfn",nonImplemented,"", "(num|vec → num|vec) \"Floors\" a number, cutting off the fractional component and leaving an integer value. If passed a vector, instead floors each of its components."},
            { "Ceiling Prfn",nonImplemented,"", "(num|vec → num|vec) \"Ceilings\" a number, raising it to the next integer value if it has a fractional component. If passed a vector, instead ceils each of its components."},
            { "Vector Exln",nonImplemented,"", "(num, num, num → vector) Combine three numbers at the top of the stack into a vector's X, Y, and Z components (bottom to top)."},
            { "Vector Dtgn",nonImplemented,"", "(vector → num, num, num) Split a vector into its X, Y, and Z components (bottom to top)."},
            { "Modulus Dstl",nonImplemented,"", "num|vec, num|vec → num|vec) Takes the modulus of two numbers. This is the amount remaining after division - for example, 5 % 2 is 1, and 5 % 3 is 2. When applied on vectors, performs the above operation elementwise."},
            { "Axial Prfn",nonImplemented,"", "(vec|num → vec|num) For a vector, coerce it to its nearest axial direction, a unit vector. For a number, return the sign of the number; 1 if positive, -1 if negative. In both cases, zero is unaffected."},
            { "Entropy Rfln",nonImplemented,"", "(→ num) Creates a random number between 0 and 1."},

            { "##STACKESCAPE##", STACKESCAPE, "", "\033[31mUnknown Pattern: I know of no such pattern to explain.\033[0m"},


    });

Pattern lookupPattern(string lookup) {
    return hexbook.lookupPattern(lookup);
}