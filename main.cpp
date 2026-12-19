#include <iostream>
#include <string>
#include <tuple>
#include <vector>

using namespace std;

const string version = "v0.1.0";
string hyperlink(const string& text, const string& url) {
    return "\033]8;;" + url + "\033\\" + text + "\033]8;;\033\\";
}


tuple<string, bool, bool> onesNumeral(int ones)
{
    string result;
    bool isStartingWithVowel = false;
    bool isEndingWithVowel = false;
    switch(ones)
    {
        case 1:
            result = "hen";
        break;
        case 2:
            result = "do";
        break;
        case 3:
            result = "tri";
        break;
        case 4:
            result = "tetra";
        break;
        case 5:
            result = "penta";
        break;
        case 6:
            result = "hexa";
        break;
        case 7:
            result = "hepta";
        break;
        case 8:
            result = "octa";
            isStartingWithVowel = true;
        break;
        case 9:
            result = "nona";
        break;
        case 10:
            result = "deca";
        break;
        default:
            result = "";
    }
    if(ones > 1)
        isEndingWithVowel = true;
    return make_tuple(result, isStartingWithVowel, isEndingWithVowel);
}

tuple<string, bool, bool> tensNumeral(int tens)
{
    string result;
    bool isStartingWithVowel = false;
    if(tens == 1)
        result = "dec";
    else if(tens == 2)
    {
        result = "icos";
        isStartingWithVowel = true;
    }
    else if(tens >= 3)
    {
        tuple<string, bool, bool> onesNumeralResult = onesNumeral(tens);
        result = (tens == 3)? get<0>(onesNumeralResult) + "acont" : get<0>(onesNumeralResult) + "cont";
        isStartingWithVowel = (tens == 8)? false : get<1>(onesNumeralResult);
    }
    else
        result = "";
    return make_tuple(result, isStartingWithVowel, false);
}

tuple<string, bool, bool> wordRoot(int noOfCarbonsInPrincipalChain)
{
    string result;
    bool isStartingWithVowel = false;
    bool isEndingWithVowel = false;
    if(noOfCarbonsInPrincipalChain == 1)
    result = "meth";
    else if (noOfCarbonsInPrincipalChain == 2)
    {
        result = "eth";
        isStartingWithVowel = true;
    }
    else if (noOfCarbonsInPrincipalChain == 3)
    result = "prop";
    else if (noOfCarbonsInPrincipalChain == 4)
    result = "but";
    else if (noOfCarbonsInPrincipalChain >= 5 && noOfCarbonsInPrincipalChain <=10)
    {
        tuple<string, bool, bool> onesNumeralResult = onesNumeral(noOfCarbonsInPrincipalChain);
        result = get<0>(onesNumeralResult).substr(0, get<0>(onesNumeralResult).length() - 1);
        isStartingWithVowel = get<1>(onesNumeralResult);
    }
    else if(noOfCarbonsInPrincipalChain == 11)
    {
        result = "undec";
        isStartingWithVowel = true;
    }
    // else if(noOfCarbonsInPrincipalChain == 12)
    // {
    //     result = "heneicos";
    //     isStartingWithVowel = true;
    // }
    else if(noOfCarbonsInPrincipalChain > 11 && noOfCarbonsInPrincipalChain < 100)
    {
        tuple<string, bool, bool> onesNumeralResult = onesNumeral(noOfCarbonsInPrincipalChain % 10);
        tuple<string, bool, bool> tensNumeralResult = tensNumeral(noOfCarbonsInPrincipalChain / 10);
        result = (get<2>(onesNumeralResult) && get<1>(tensNumeralResult))?get<0>(onesNumeralResult) + get<0>(tensNumeralResult).substr(1):get<0>(onesNumeralResult) + get<0>(tensNumeralResult);
        isStartingWithVowel = (get<0>(onesNumeralResult)!="")?get<1>(onesNumeralResult):get<1>(tensNumeralResult);
        isEndingWithVowel = get<2>(tensNumeralResult);
    }
    else if(noOfCarbonsInPrincipalChain == 100)
        result = "hect";
    else
        result = "";
    return make_tuple(result, isStartingWithVowel, isEndingWithVowel);
}

vector<tuple<int,int,string>> correctLocants(vector<tuple<int,int,string>> fromLeft, vector<tuple<int,int,string>> fromRight)
{
    int n = fromLeft.size();
    for(int i = 0; i < n; i++)
    {
        if(get<1>(fromLeft[i]) < get<1>(fromRight[i]))
            return fromLeft;
        else if(get<1>(fromLeft[i]) > get<1>(fromRight[i]))
            return fromRight;
    }
    for(int i = 0; i < n; i++)
    {
        if(get<0>(fromLeft[i]) < get<0>(fromRight[i]))
            return fromLeft;
        else if(get<0>(fromLeft[i]) > get<0>(fromRight[i]))
            return fromRight;
    }
    for(int i = 0; i < n; i++)
    {
        if(get<2>(fromLeft[i]) < get<2>(fromRight[i]))
            return fromLeft;
        else if(get<2>(fromLeft[i]) > get<2>(fromRight[i]))
            return fromRight;
    }
    return fromLeft;
}

string alkene(vector<int> doubleBondLocants, int noOfCarbons)
{
    int noOfDoubleBonds = doubleBondLocants.size();
    string result="-";
    if(noOfDoubleBonds == 1 && noOfCarbons <= 3)
        return "ene";
    for(int i = 0; i < noOfDoubleBonds; i++)
    {
        if(i > 0)
            result += ",";
        result += to_string(doubleBondLocants[i]);
    }
    result+= "-";
    result+= (noOfDoubleBonds > 1)? (noOfDoubleBonds == 2)? "di":get<0>(onesNumeral(noOfDoubleBonds)): "";
    result+= "ene";
    return result;
}

string alkyne(vector<int> tripleBondLocants, int noOfCarbons)
{
    int noOfTripleBonds = tripleBondLocants.size();
    string result="-";
    if(noOfTripleBonds == 1 && noOfCarbons <= 3)
        return "yne";
    for(int i = 0; i < noOfTripleBonds; i++)
    {
        if(i > 0)
            result += ",";
        result += to_string(tripleBondLocants[i]);
    }
    result+= "-";
    result+= (noOfTripleBonds > 1)? (noOfTripleBonds == 2)? "di":get<0>(onesNumeral(noOfTripleBonds)): "";
    result+= "yne";
    return result;
}

string input()
{
    string smiles;
    cout << "Please enter the SMILES notation for the compound you want to name: " << endl;
    
    startOfProgram:
    cin >> smiles;
    cout << "You entered: " << smiles << endl
    << "If correct, press Y, else press N to re-enter the SMILES notation: " << endl;
    char confirmation;
    entryOfConfirmation:
    cin >> confirmation;
    if(confirmation == 'N' || confirmation == 'n')
    {
        cout << "Please re-enter the SMILES notation for the compound you want to name: " << endl;
        goto startOfProgram;
    }
    else if(confirmation != 'Y' && confirmation != 'y')
    {
        cout << "Invalid input. Please enter Y or N." << endl;
        goto entryOfConfirmation;
    }
    cout << "Thank you for confirming the SMILES notation." << endl;

    return smiles;
}

int main() 
{
    cout << "Welcome to IUPAC Nomenclature!" << endl 
    << "Our world is vast and full of different chemical compounds. There are so many of them, and each has its own unique name." << endl
    << "The International Union of Pure and Applied Chemistry (IUPAC) has established a systematic way to name chemical compounds." << endl
    << "This program will help you name chemical compounds according to IUPAC rules." << endl
    << "You may note the version is " << version << " and check the features and limitations of this version in the docs/SUPPORTED_COMPOUNDS.md file attatched." << endl
    << "But first, you need to understand how to input the chemical formula correctly. You can't simply draw the compound and expect the program to understand it." << endl
    << "We will use the SMILES(Simplified Molecular Input Line Entry System) notation to represent chemical compounds." << endl
    << "SMILES is a way to represent a chemical structure in a linear text format." << endl
    << "For example, the SMILES notation for water is 'O', and for methane is 'C'." << endl
    << "You can find the SMILES notation for any compound here : "<< hyperlink("Daylight SMILES Theory Manual", "https://www.daylight.com/dayhtml/doc/theory/theory.smiles.html?utm_source=chatgpt.com") << endl
    << "Once you have the SMILES notation for your compound, you can input it into the program, and it will generate the IUPAC name for you." << endl
    << "Let's get started!" << endl<< endl<< endl;
    
    string smiles, IUPACName;
    smiles = input();
    
    int n = smiles.length();
    int noOfCarbonsInPrincipalChain = 0;
    vector<tuple<int, int, string>> locants1;
    vector<tuple<int, int, string>> locants2;
    vector<int> doubleBondLocants;
    vector<int> tripleBondLocants;
    for(int i = 0; i < n; i++)
    {
        if(smiles[i] == 'C')
            noOfCarbonsInPrincipalChain++;
        else if(smiles[i] == '=')
            locants1.push_back({noOfCarbonsInPrincipalChain, 2, "d"});
        else if(smiles[i] == '#')
            locants1.push_back({noOfCarbonsInPrincipalChain, 2, "t"});
        else
        {
            cout << "Sorry, this version of the program does not support the SMILES notation you entered. Please check the docs/SUPPORTED_COMPOUNDS.md file for supported compounds." << endl;
            return 1;   
        }
    }
    for(int i = int(locants1.size()) - 1; i >= 0; i--)
        locants2.push_back({noOfCarbonsInPrincipalChain - get<0>(locants1[i]), get<1>(locants1[i]), get<2>(locants1[i])});
    vector<tuple<int, int, string>> locants = correctLocants(locants1, locants2);
    for(int i = 0; i < locants.size(); i++)
    {
        if(get<2>(locants[i]) == "d")
            doubleBondLocants.push_back(get<0>(locants[i]));
        else if(get<2>(locants[i]) == "t")
            tripleBondLocants.push_back(get<0>(locants[i]));
    }
    tuple<string, bool, bool> wordRootResult = wordRoot(noOfCarbonsInPrincipalChain);
    string alkeneResult = alkene(doubleBondLocants, noOfCarbonsInPrincipalChain);
    string alkyneResult = alkyne(tripleBondLocants, noOfCarbonsInPrincipalChain);
    IUPACName = get<0>(wordRootResult);
    if(doubleBondLocants.size() > 0 && tripleBondLocants.size() > 0)
    {
        if(doubleBondLocants.size() > 1)
            IUPACName += "a";
        alkeneResult.pop_back();
        IUPACName += alkeneResult;
        IUPACName += alkyneResult;
    }
    else if(doubleBondLocants.size() > 0)
    {
        if(doubleBondLocants.size() > 1)
            IUPACName += "a";
        IUPACName += alkeneResult;
    }
    else if(tripleBondLocants.size() > 0)
    {
        if(tripleBondLocants.size() > 1)
            IUPACName += "a";
        IUPACName += alkyneResult;
    }
    else
    {
        if(get<2>(wordRootResult))
            IUPACName += "ne";
        else
            IUPACName += "ane";
    }

    cout << "The IUPAC name for the compound with SMILES notation " << smiles << " is: " << IUPACName << endl << endl << endl;




    cout << "Thanks for using IUPAC Nomenclature Software! If you have any feedback or suggestions, please feel free to reach out to us at our " << hyperlink("Email Address","mailto:shivamawasthi0212@gmail.com?subject=IUPAC%20Nomenclature%20Software%20Query") << "." << endl;
    return 0;
}