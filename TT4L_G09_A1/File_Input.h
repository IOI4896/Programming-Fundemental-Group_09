#ifndef FILE_INPUT_H
#define FILE_INPUT_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;
// Reads the contents of the input file.
string readFile(const string& filename)
{
    ifstream inputFile(filename);

    if (!inputFile.is_open())
    {
        cerr << "Error: Cannot open " << filename << endl;
        return "";
    }

    string content;
    string line;

    while (getline(inputFile, line))
    {
        content += line + "\n";
    }

    inputFile.close();

    return content;
}
// Separates the input into individual commands.
vector<string> splitCommands(const string& content)
{
    vector<string> commands;
    string command;
    bool inQuotes = false;

    for (char ch : content)
{
    if (ch == '"')
    {
        inQuotes = !inQuotes;
    }

    command += ch;

    if (ch == ';' && !inQuotes)
{
    size_t start = command.find_first_not_of(" \t\r\n");

    if (start != string::npos)
    {
        commands.push_back(command.substr(start));
    }

    command.clear();
}
}

    return commands;
}
#endif