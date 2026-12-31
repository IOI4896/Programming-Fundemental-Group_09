#ifndef MARKSHEET_H
#define MARKSHEET_H

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
using namespace std;

// Store the column name and data type
struct Column
{
    string name;
    string type;
};

// Store one marksheet
struct Marksheet
{
    string name;
    vector<Column> columns;
    vector<vector<string> > rows;
};

// Manage the marksheet data
class MarksheetManager
{
private:
    string outputFileName;
    string inputFileName;
    vector<Marksheet> marksheets;

public:

    // CREATE FILE
    void createFile(string outputName)
    {
        outputFileName = outputName;

        ofstream file(outputFileName.c_str());

        if (file.is_open())
        {
            cout << "Output file created." << endl;
            file.close();
        }
        else
        {
            cout << "Error creating output file." << endl;
        }
    }

    // MARKBOOKS
    void markbooks(string inputName)
    {
        inputFileName = inputName;

        cout << "C:\\markbooks\\" << inputFileName << endl;
    }

    // CREATE MARKSHEET
    bool createMarksheet(string sheetName, vector<Column> columns)
    {
        if (columns.size() == 0)
        {
            cout << "Error: No columns found." << endl;
            return false;
        }

        if (columns.size() > 10)
        {
            cout << "Error: Maximum 10 columns allowed." << endl;
            return false;
        }

        // Check whether marksheet already exists
        for (int i = 0; i < marksheets.size(); i++)
        {
            if (marksheets[i].name == sheetName)
            {
                cout << "Error: Marksheet already exists." << endl;
                return false;
            }
        }

        // Check column data types
        for (int i = 0; i < columns.size(); i++)
        {
            if (columns[i].type != "str" &&
                columns[i].type != "int")
            {
                cout << "Error: Invalid data type." << endl;
                return false;
            }
        }

        Marksheet newSheet;

        newSheet.name = sheetName;
        newSheet.columns = columns;

        marksheets.push_back(newSheet);

        cout << "Marksheet created successfully." << endl;

        return true;
    }

    // MARKSHEETS
    void showMarksheets()
    {
        if (marksheets.size() == 0)
        {
            cout << "No marksheets available." << endl;
            return;
        }

        for (int i = 0; i < marksheets.size(); i++)
        {
            cout << marksheets[i].name << endl;
        }
    }

    // INSERT INTO
    bool insertInto(string sheetName, int location,
                    vector<string> values)
    {
        int sheetPosition = -1;

        // Find the marksheet
        for (int i = 0; i < marksheets.size(); i++)
        {
            if (marksheets[i].name == sheetName)
            {
                sheetPosition = i;
                break;
            }
        }

        if (sheetPosition == -1)
        {
            cout << "Error: Marksheet not found." << endl;
            return false;
        }

        // Check number of values
        if (values.size() != marksheets[sheetPosition].columns.size())
        {
            cout << "Error: Incorrect number of values." << endl;
            return false;
        }

        // Check integer columns
        for (int i = 0; i < values.size(); i++)
        {
            if (marksheets[sheetPosition].columns[i].type == "int")
            {
                if (values[i].empty())
                {
                    cout << "Error: Invalid integer value." << endl;
                    return false;
                }

                int start = 0;

                if (values[i][0] == '-' || values[i][0] == '+')
                {
                    start = 1;
                }

                if (start == values[i].size())
                {
                    cout << "Error: Invalid integer value." << endl;
                    return false;
                }

                for (int j = start; j < values[i].size(); j++)
                {
                    if (values[i][j] < '0' || values[i][j] > '9')
                    {
                        cout << "Error: Invalid integer value." << endl;
                        return false;
                    }
                }
            }
        }

        // Check LOC position
        if (location < 1 ||
            location > 
            (int)marksheets[sheetPosition].rows.size() + 1)
        {
            cout << "Error: Invalid LOC position." << endl;
            return false;
        }

        // Insert student row
        marksheets[sheetPosition].rows.insert(
            marksheets[sheetPosition].rows.begin() + (location - 1),
            values
        );

        cout << "Student row inserted successfully." << endl;

        return true;
    }

    // Return marksheet data for other parts of the program
    vector<Marksheet>& getMarksheets()
    {
        return marksheets;
    }

    string getOutputFileName()
    {
        return outputFileName;
    }
};

#endif
