
#ifndef FILE_OUTPUT_H
#define FILE_OUTPUT_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "Marksheet.h"

using namespace std;

// Convert a value into CSV format.
inline string escapeCsvField(const string& value)
{
    if (value.find_first_of(",\"\n\r") == string::npos)
        return value;

    string result = "\"";

    for (char ch : value)
    {
        if (ch == '"')
            result += "\"\"";
        else
            result += ch;
    }

    result += "\"";
    return result;
}

// Convert a row into a CSV line.
inline string createCsvLine(const vector<string>& row)
{
    string line;

    for (size_t i = 0; i < row.size(); i++)
    {
        if (i > 0)
            line += ",";

        line += escapeCsvField(row[i]);
    }

    return line;
}

// Display column letters in the console.
inline void displayColumnLetters(size_t count)
{
    cout << "-";

    for (size_t i = 0; i < count; i++)
    {
        cout << "," << static_cast<char>('A' + i);
    }

    cout << endl;
}

// Print marksheet and save CSV output.
inline bool printMarksheet(
    const Marksheet& sheet,
    const string& outputFilename)
{
    displayColumnLetters(sheet.columns.size());

    vector<string> columnNames;

    for (size_t i = 0; i < sheet.columns.size(); i++)
    {
        columnNames.push_back(sheet.columns[i].name);
    }

    cout << "0," << createCsvLine(columnNames) << endl;

    vector<string> outputLines;

    outputLines.push_back(createCsvLine(columnNames));

    for (size_t i = 0; i < sheet.rows.size(); i++)
    {
        cout << i + 1 << ","
            << createCsvLine(sheet.rows[i]) << endl;

        outputLines.push_back(createCsvLine(sheet.rows[i]));
    }

    ofstream outputFile(outputFilename.c_str());

    if (!outputFile.is_open())
    {
        cerr << "Error: Cannot open output file."
            << endl;
        return false;
    }

    for (size_t i = 0; i < outputLines.size(); i++)
    {
        outputFile << outputLines[i] << '\n';
    }

    outputFile.close();

    if (outputFile.fail())
    {
        cerr << "Error writing output file." << endl;
        return false;
    }

    return true;
}

// Find a marksheet by name and print it.
inline bool printMarksheetByName(
    MarksheetManager& manager,
    const string& sheetName)
{
    vector<Marksheet>& sheets = manager.getMarksheets();

    for (size_t i = 0; i < sheets.size(); i++)
    {
        if (sheets[i].name == sheetName)
        {
            return printMarksheet(
                sheets[i],
                manager.getOutputFileName()
            );
        }
    }

    cerr << "Error: Marksheet not found." << endl;
    return false;
}

#endif
