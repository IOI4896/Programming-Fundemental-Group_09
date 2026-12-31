/*
*********************************************************
Program: TT4L_G09_main.cpp
Course: CCP6114 Programming Fundamentals
Lecture Class: TC1L
Tutorial Class: TT4L
Group: G09
Trimester: 2630
Member_1: 262UC251HW |  Ngoo Zi Yan | NGOO.ZI.YAN1@student.mmu.edu.my | 016-7577970
Member_2: 262UC26437 |  Muhammad Asyraf | MUHAMMAD.ASYRAF.SHAZRULNI@student.mmu.edu.my | 01165084357
Member_3: 262UC253KQ | Taniiska Partipan | TANIISKA.PARTIPAN1@student.mmu.edu.my | 0168837901
Member_4: 262UC2646W | BANNAHIAH AMNI | Ban.nahiah.amni@student.mmu.edu.my | +601161432174
*********************************************************

Task Distribution:
Member_1: Project Coordination and Documentation Management.
Member_2: File Input and Command Reading.
Member_3: Marksheet and Data Management.
Member_4: File Output, PRINT and Integration.
*********************************************************
*/

#include "File_Input.h"
#include "File_Output.h"

using namespace std;

// Remove unnecessary spaces from a string.
string trim(string value)
{
    size_t start = value.find_first_not_of(" \t\r\n");

    if (start == string::npos)
        return "";

    size_t end = value.find_last_not_of(" \t\r\n");

    return value.substr(start, end - start + 1);
}

// Extract quoted strings from a command.
vector<string> extractQuotedStrings(const string& text)
{
    vector<string> values;
    bool insideQuotes = false;
    string value;

    for (char ch : text)
    {
        if (ch == '"')
        {
            if (insideQuotes)
                values.push_back(value);

            value.clear();
            insideQuotes = !insideQuotes;
        }
        else if (insideQuotes)
        {
            value += ch;
        }
    }

    return values;
}

// Extract values from an INSERT INTO command.
vector<string> extractValues(const string& text)
{
    vector<string> values;
    string value;
    bool insideQuotes = false;

    for (char ch : text)
    {
        if (ch == '"')
        {
            insideQuotes = !insideQuotes;
        }
        else if (ch == ',' && !insideQuotes)
        {
            values.push_back(trim(value));
            value.clear();
            continue;
        }
        else
        {
            value += ch;
        }
    }

    if (!trim(value).empty())
        values.push_back(trim(value));

    for (string& item : values)
    {
        item = trim(item);

        if (item.size() >= 2 &&
            item.front() == '"' &&
            item.back() == '"')
        {
            item = item.substr(1, item.size() - 2);
        }
    }

    return values;
}

// Process one command from the input file.
bool processCommand(
    string command,
    MarksheetManager& manager,
    const string& inputFilename)
{
    command = trim(command);

    if (!command.empty() && command.back() == ';')
        command.pop_back();

    command = trim(command);

    // CREATE FILE
    if (command.find("CREATE FILE ") == 0)
    {
        string filename = trim(
            command.substr(string("CREATE FILE ").size())
        );

        manager.createFile(filename);
        return true;
    }

    // MARKBOOKS
    if (command == "MARKBOOKS")
    {
        manager.markbooks(inputFilename);
        return true;
    }

    // CREATE MARKSHEET
    if (command.find("CREATE MARKSHEET ") == 0)
    {
        size_t bracket = command.find('(');

        if (bracket == string::npos)
        {
            cerr << "Error: Invalid CREATE MARKSHEET command."
                << endl;
            return false;
        }

        string sheetName = trim(
            command.substr(
                string("CREATE MARKSHEET ").size(),
                bracket - string("CREATE MARKSHEET ").size()
            )
        );

        vector<string> columnData =
            extractQuotedStrings(command);

        if (columnData.size() % 2 != 0)
        {
            cerr << "Error: Invalid column definition."
                << endl;
            return false;
        }

        vector<Column> columns;

        for (size_t i = 0; i < columnData.size(); i += 2)
        {
            Column column;
            column.name = columnData[i];
            column.type = columnData[i + 1];

            columns.push_back(column);
        }

        return manager.createMarksheet(sheetName, columns);
    }

    // MARKSHEETS
    if (command == "MARKSHEETS")
    {
        manager.showMarksheets();
        return true;
    }

    // INSERT INTO
    if (command.find("INSERT INTO ") == 0)
    {
        size_t locPosition = command.find(" LOC ");
        size_t setPosition = command.find(" SET ");

        if (locPosition == string::npos ||
            setPosition == string::npos ||
            setPosition <= locPosition)
        {
            cerr << "Error: Invalid INSERT INTO command."
                << endl;
            return false;
        }

        string sheetName = trim(
            command.substr(
                string("INSERT INTO ").size(),
                locPosition - string("INSERT INTO ").size()
            )
        );

        int location = 0;

        try
        {
            location = stoi(
                trim(command.substr(
                    locPosition + 5,
                    setPosition - (locPosition + 5)
                ))
            );
        }
        catch (...)
        {
            cerr << "Error: Invalid LOC position." << endl;
            return false;
        }

        size_t openBracket = command.find('[', setPosition);
        size_t closeBracket = command.find(']', openBracket);

        if (openBracket == string::npos ||
            closeBracket == string::npos)
        {
            cerr << "Error: Invalid INSERT values."
                << endl;
            return false;
        }

        vector<string> values = extractValues(
            command.substr(
                openBracket + 1,
                closeBracket - openBracket - 1
            )
        );

        return manager.insertInto(
            sheetName,
            location,
            values
        );
    }

    // PRINT
    if (command.find("PRINT ") == 0)
    {
        string sheetName = trim(
            command.substr(string("PRINT ").size())
        );

        return printMarksheetByName(manager, sheetName);
    }

    cerr << "Error: Unknown command: " << command << endl;
    return false;
}

// Main program.
int main()
{
    const string inputFilename = "fileInput.ms";

    // Read the input file.
    string content = readFile(inputFilename);

    if (content.empty())
    {
        cerr << "Error: Input file is empty or unavailable."
            << endl;
        return 1;
    }

    // Split the input into separate commands.
    vector<string> commands = splitCommands(content);

    if (commands.empty())
    {
        cerr << "Error: No commands found." << endl;
        return 1;
    }

    // Create the marksheet manager.
    MarksheetManager manager;

    // Execute commands in their original order.
    for (size_t i = 0; i < commands.size(); i++)
    {
        if (!processCommand(
            commands[i],
            manager,
            inputFilename))
        {
            cerr << "Error: Command processing failed at "
                << i + 1 << endl;

            return 1;
        }
    }

    cout << "\nAll commands processed successfully."
        << endl;

    return 0;
}
