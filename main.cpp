//
// Project 1 - Gerrymandering
// Jesse Martinez
// UIN: 658653608
// University of Illinois Chicago
// CS 251, Spring 2023
//

#include "ourvector.h"
#include <iostream>
#include <math.h>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;


// @function: menu
// @brief: displays the menu for the user and receives their input.
// @params: -bool dataLoaded: boolean variable to see if there is data loaded or not.
//          -bool stateLoaded: boolean variable to see if there is a selected state.
//          -string& menuOption: string variable that is passed by ref so the menu option can update accordingly.
//                               used to store the menu options.
//          -string state: string variable to store the state information.
void menu(bool districtLoaded, bool eligibleVotersLoaded, bool stateFound, string& menuOption, string& state, string stateInput, bool& alreadyLoaded)
{
    cout << "\nData loaded? ";
    if(districtLoaded == true && eligibleVotersLoaded == true){
        cout << "Yes" << endl;
        alreadyLoaded = true;
    }
    else{
        cout << "No" << endl;
    }

    cout << "State: ";
    if(stateFound == true){

        cout << state << "\n" << endl;
    }
    else
    {
        cout << " N/A\n" << endl;
    }
    
    cout << "Enter command: ";
    cin >> menuOption;
    cout << "\n-----------------------------\n";
}
//---------------------------------------------------------------------------
/*
    @function: loadDataMenu()
    @brief: In this function, we get a file from input and we open the file to read its contents.
            After we open the file, we need to parse the strings from each line in the file. To 
            do so, we have to use the getline() function to get the entire string one by one and assign 
            different variables and store them into their proper vectors. Once we are done reading from the file, 
            we can close it. This function does not return a value
    @params: -string file1: stores the file name for districts
             -int& totalDemocratVotes: stores the total number of votes when added together(pass by ref)
             -int& totalRepublicanVotes: stores the total number of votes when added together(pass by ref)
             -ourvector<string>& stateVect: stores the states in a vector(pass by ref)
             -ourvector<string>& districts: stores the number of districts in each state(pass by ref)
             -ourvector<int>& allDemocratVotes: stores total number of democrat votes in each state(pass by ref)
             -ourvector<int>& allRepublicanVotes: stores total number of republican votes in each state(pass by ref)
             -ourvector<int>& districtDemocratVotes: stores all district votes for democrats
             -ourvector<int>& districtRepublicanVotes: stores all district votes for republicans
             -bool& validFile1: stores boolean value to see if the file is valid
             -bool& dataLoaded: stores boolean value to see if the data is loaded
*/
void loadDistricts(string& file1, int& totalDemocratVotes, int& totalRepublicanVotes,
                  ourvector<string>& stateVect, ourvector<string>& districts, ourvector<int>& allDemocratVotes,
                  ourvector<int>& allRepublicanVotes, ourvector<int>& districtDemocratVotes, ourvector<int>& districtRepublicanVotes,
                  bool& validFile1, bool& dataLoaded)
{
    ifstream infile;
    infile.open(file1);
    if(!infile.is_open()){
        validFile1 = false;
        return;
    }
    else
    {
        string line;
        string states, districtNumber, democraticVote, republicanVote;
        int counter = 0;
        int totalWastedRepublicanVotes, totalWastedDemocratVotes = 0;
        while(getline(infile, line))
        {
            stringstream entireLine(line);
            getline(entireLine, states, ',');
            stateVect.push_back(states);

            while(entireLine.good())
            {
                getline(entireLine, districtNumber, ',');
                if(districtNumber == "AL") districtNumber = "1";

                getline(entireLine, democraticVote, ',');
                totalDemocratVotes = totalDemocratVotes + stoi(democraticVote);
                districtDemocratVotes.push_back(stod(democraticVote));
                
                getline(entireLine, republicanVote, ',');
                totalRepublicanVotes = totalRepublicanVotes + stoi(republicanVote);

                districtRepublicanVotes.push_back(stod(republicanVote));
            }
            districts.push_back(districtNumber);
            allDemocratVotes.push_back(totalDemocratVotes);
            totalDemocratVotes = 0; //reset the value
            allRepublicanVotes.push_back(totalRepublicanVotes);
            totalRepublicanVotes = 0;
        }
        infile.close();
        dataLoaded = true;
    }
}
//---------------------------------------------------------------------------
/*
    @name: loadEligibleVoters()
    @brief: In this function, we read in a file and we take the contents of this file and store it into
            a vector that holds the number of eligible voters in each state. We can ignore the state input
            from the file because we already have the states from reading in the district files. Once we are 
            done reading the file is closed. 
    @params: -string& file2: stores the file name for eligible voters
             -bool& dataLoaded: stores boolean value to check if the data is loaded
             -ourvector<int>& eligibleVoters: stores the number of eligible voters in each state
             -ourvector<string>& temp: stores all state names from eligible voters file
             -bool& validFile2 : stores boolean value to check if the second file is valid
*/
void loadEligibleVoters(string& file2, bool& dataLoaded, ourvector<int>& eligibleVoters, ourvector<string>& temp, bool& validFile2)
{
    ifstream infile;
    infile.open(file2);
    if(!infile.is_open()){
        validFile2 = false;
        return;
    }
    else
    {
        string line; 
        string state, voters;

        while(getline(infile, line))
        {
            stringstream entireLine(line);
            getline(entireLine, state, ','); //ignore since we have the states already
            temp.push_back(state);
            while(entireLine.good())
            {
                getline(entireLine, voters);
            }
            eligibleVoters.push_back(stoi(voters));
        }
        infile.close();

        dataLoaded = true;
    }
    
}
//---------------------------------------------------------------------------
/*
    @name: swap()
    @brief: In this helper function, it swaps the values of 2 strings to aid in sorting
    @params: -string& x: string variable for comparison
             -string& x: string variable for comparison
*/
void swap(string& x, string&y)
{
    string temp = x;
    x = y;
    y = temp;
}
//---------------------------------------------------------------------------
/*
    @name: sortVector()
    @brief: In this helper function, sorts the vector that stores all of the district states
    @params: -ourvector<string>& states: vector that stores the states
*/
void sortVector(ourvector<string> &states)
{
    for(int i = 1; i < states.size(); i++)
    {
        for(int j = 0; j < i; j++)
        {
            if(states[i] < states[j])
            {
                swap(states[i], states[j]);
            }
        }
    }
}
//---------------------------------------------------------------------------
/*
    @name: checkSameStates()
    @brief: In this helper function, it checks to see if there are any states that are the 
            same from the 2 vectors
    @params: -ourvector<string> stateVect: vector that stores the states from district file
             -ourvector<string> tempState: vector that stores states from eligible voters file
*/
void checkSameStates(ourvector<string> stateVect, ourvector<string>& tempState)
{
    int skipIndex;
    ourvector<string> newStates;
    int i, j = 0;
    
    while(i < stateVect.size() -1 && j < tempState.size()-1)
    {
        //cout << stateVect[i] << ',' << tempState[j] << endl;
        if(stateVect[i] == tempState[j])
        {
            newStates.push_back(stateVect[i]);
            i++;
            j++;
        }
        else if(stateVect[i] < tempState[j])
        {
            i++;
        }
        else{
            j++;
        }
    }

}
//---------------------------------------------------------------------------
/*
    @name: displayLoadMenu()
    @brief: This function displays the load menu, which prints out all of the file contents that we want
    @params: -string file1: stores district file name
             -string file2: stores eligible voters file name
             -ourvector<string> stateVect: stores state names
             -ourvector<string> districts: stores number of districts in each state
             -ourvector<int> eligibleVoters: stores the number of eligible voters
             -ourvector<string> tempState: stores the states from eligbible voters file
             -bool validFile1: boolean value to determine if the file is valid
             -bool validFile2: boolean value to determine if the file is valid
             -bool alreadyLoaded: boolean value to determine if the data is already loaded
*/
//----------------------------------------------------------------------------
void displayLoadMenu(string file1, string file2, ourvector<string> stateVect, ourvector<string> districts, ourvector<int> eligibleVoters, ourvector<string> tempState,
                     bool validFile1, bool validFile2, bool alreadyLoaded)
{
    if(alreadyLoaded == true){
        cout << "\nAlready read data in, exit and start over." << endl;
        return;
    }
    
    if(validFile1 == false){
        cout << "\nInvalid first file, try again." << endl;
        return;
    }
    cout << "\nReading: " << file1 << endl;
    for(size_t i = 0; i < stateVect.size(); i++)
    {
        cout << "..." << stateVect[i] << "..." << districts[i] << " districts total" << endl;
    } cout << endl;
    
    int eligibleVoterSize = eligibleVoters.size();
    int tempStateSize = tempState.size();

    if(validFile2 == false){
        cout << "\nInvalid second file, try again." << endl;
        return;
    }
    sortVector(stateVect);
    //checkSameStates(stateVect, tempState);
    cout << "Reading: " << file2 << endl;
    for(size_t j = 0; j < eligibleVoterSize; j++)
    {
        cout << "..." << tempState[j] << "..." << eligibleVoters[j] << " eligible voters" << endl;
    }
}

//---------------------------------------------------------------------------
/*
    @name: firstLetterToUpper()
    @brief: In this helper function, it converts the first letter of each state to uppercase
    @params: -string state: stores the state string
*/
string firstLetterToUpper(string state)
{
    for(size_t i = 0; i < state.size(); i++)
    {
        if(i == 0 || state[i - 1] == ' ')
        {
            state[i] = toupper(state[i]);
        }
    }
    return state;
}
/*
    @name: t()
    @brief: In this helper function, it converts input to lowercase
    @params: -string stateIndex: stores the string that is going to be converted to lowercase
*/
//---------------------------------------------------------------------------
string ToLowerCase(string stateIndex)
{
    string temp = stateIndex;
    for(size_t i = 0; i < temp.size(); i++){
        if(temp[i] >= 'A' && temp[i] <= 'Z'){
            temp[i] = tolower(temp[i]);
        }
    }
    return temp;
}
/*
    @name: makeInputLowerCase()
    @brief: In this function, it takes the user input and uses the helper function firstLetterToUpper()
            to convert the input to lowercase
    @params: -string stateInput: stores the user input for the state
             -ourvector<string>& stateVect: stores the states
*/
//---------------------------------------------------------------------------
void makeInputLowerCase(string stateInput, ourvector<string>& stateVect)
{
    for(int i = 0; i < stateInput.size(); i++){
        stateInput[i] = tolower(stateInput[i]);
    }
    for(int i = 0; i < stateVect.size(); i++){
        stateVect[i] = ToLowerCase(stateVect[i]);
    }
}
/*
    @name: search()
    @brief: In this function, it searches through the state vector and finds an element that matches with
            the state input
    @params: -ourvector<string> stateVect: stores the states
             -string& stateInput: stores the input
             -string& state: updates the state value in main 
             -int& searchIndex: stores the index of the state that was found
             -bool& stateFound:  updates to true if the state is found in vector
             -bool alreadyLoaded: checks to see if the data is already loaded in
*/
//---------------------------------------------------------------------------
void search(ourvector<string> stateVect, string& stateInput, string& state, int& searchIndex, bool& stateFound, bool alreadyLoaded)
{
    if(alreadyLoaded == false){
        cout << "\nNo data loaded, please load data first." << endl;
        return;
    }
    makeInputLowerCase(stateInput, stateVect);
    for(size_t i = 0; i < stateVect.size(); i++)
    {
        if(stateVect[i] == stateInput)
        {
            state = firstLetterToUpper(stateVect[i]);
            stateFound = true;
            searchIndex = i;
            break;
        }
        
    }
    if(stateFound == false)
    {
        cout << "\nState does not exist, search again." << endl;
    }

}
/*
    @name: gerrymanderingMenu()
    @brief: In this function, it displays the gerrymandering menu
    @params: -int numDistricts: stores the number of districts a state has
*/
//---------------------------------------------------------------------------
void gerrymanderingMenu(int numDistricts)
{
    cout << "Gerrymandered: ";
    if(numDistricts > 3){
        cout << "No" << endl;
    }
    else
    {
        cout << "Yes" << endl;
    }
}
/*
    @name: calcGerrymandering()
    @brief: In this function, it calculates if there is gerrymandering for the state. It calculates it by 
            comparing democrat and republican votes from each district and depending on whether democrats
            or republicans won changes how wasted votes is updates. After calculating this, we can now divide 
            both total wasted votes by each other to get the efficiency gap to determine if the state was 
            gerrymandered
    @params: -ourvector<string> districts: stores the number of districts in each state
             -int searchIndex: stores the state index to access the correct element
             -ourvector<int> districtDemocratVotes: stores ALL democratic votes by district
             -ourvector<int> districtRepublicanVotes: stores ALL republican votes by district
             -ourvector<string> stateVect: stores states
             -bool stateFound: verifies to see if the state was found
*/
//---------------------------------------------------------------------------
void calcGerrymandering(ourvector<string> districts, int searchIndex, ourvector<int> districtDemocratVotes,
                        ourvector<int> districtRepublicanVotes, ourvector<string> stateVect, bool stateFound)
{
    if(stateFound == false){
        cout << "\nNo state indicated, please search for a state first." << endl;
        return;
    }

    int numDistricts;
    int startingIndex, endIndex;
    
    for(size_t i = 0; i < districts.size(); i++)
    {
        if(i == searchIndex){
            numDistricts = stoi(districts[i]);
            break;
        }
        startingIndex += stoi(districts[i]);
    }
    startingIndex--;
    endIndex = startingIndex + numDistricts;

    
    double totalWastedDemocrat = 0;
    double totalWastedRepublican = 0;
    double total = 0;
    for(int i = startingIndex; i < districtDemocratVotes.size(); i++)
    {
       if(i == endIndex)
        {
            break;
        } 
        total = districtDemocratVotes[i] + districtRepublicanVotes[i];
        double overHalf = round(total / 2.0);

        //who won?
        if(districtDemocratVotes[i] > overHalf) //democrats
        {
            totalWastedDemocrat += (districtDemocratVotes[i] - overHalf);
            totalWastedRepublican += districtRepublicanVotes[i];
        }
        else if(districtRepublicanVotes[i] > overHalf)
        {
            
            totalWastedDemocrat += districtDemocratVotes[i];
            totalWastedRepublican += (districtRepublicanVotes[i] - overHalf);

        }
    }
}
//---------------------------------------------------------------------------
    int main() {
   
    cout << "Welcome to the Gerrymandering app!" << endl;

    string menuOption;
    string file1; 
    string file2;
    string stateInput;
    int searchIndex;
    bool alreadyLoaded = false;
    bool validFile1 = true;
    bool validFile2 = true;
    bool districtLoaded = false;
    bool eligibleVotersLoaded = false;
    bool stateFound = false;
    string state;
    int totalDemocratVotes = 0;
    int totalRepublicanVotes = 0;
    ourvector<string> stateVect;
    ourvector<string> tempState; 
    ourvector<string> districts;
    ourvector<int> districtDemocratVotes;
    ourvector<int> districtRepublicanVotes;
    ourvector<int> democratVotes; 
    ourvector<int> republicanVotes;
    ourvector<int> allDemocratVotes;
    ourvector<int> allRepublicanVotes;
    ourvector<int> eligibleVoters;

    menu(districtLoaded, eligibleVotersLoaded, stateFound, menuOption, state, stateInput, alreadyLoaded);
    
    while(menuOption != "exit")
    {
        //menu options
        if(menuOption == "load")
        {
            //load in the data here
            cin >> file1 >> file2;
            loadDistricts(file1, totalDemocratVotes, totalRepublicanVotes, stateVect, districts, allDemocratVotes, allRepublicanVotes, districtDemocratVotes, districtRepublicanVotes, validFile1, districtLoaded);

            loadEligibleVoters(file2, eligibleVotersLoaded, eligibleVoters, tempState, validFile2);
            //checkSameStates(stateVect, tempState);
            displayLoadMenu(file1, file2, stateVect, districts, eligibleVoters, tempState, validFile1, validFile2, alreadyLoaded);
        
        }
        else if(menuOption == "search")
        {
            getline(cin >> ws, stateInput);
            
            makeInputLowerCase(stateInput, stateVect);
            search(stateVect, stateInput, state, searchIndex, stateFound, alreadyLoaded);
            
        }
        else if(menuOption == "stat")
        {
            //get stats for data here
            calcGerrymandering(districts, searchIndex, districtDemocratVotes, districtRepublicanVotes, stateVect, stateFound);
            //-perform calculations here to see if there is Gerrymandering
            //-need to look up formula

        }
        else if(menuOption == "plot")
        {
            //plot data on "graph" here
        }
        menu(districtLoaded, eligibleVotersLoaded, stateFound, menuOption, state, stateInput, alreadyLoaded);
    }
    
    stateVect._stats();
    tempState._stats(); 
    districts._stats();
    districtDemocratVotes._stats();
    districtRepublicanVotes._stats();
    democratVotes._stats(); 
    republicanVotes._stats();
    allDemocratVotes._stats();
    allRepublicanVotes._stats();
    eligibleVoters._stats();

    return 0; //make C++ happy :)
}
