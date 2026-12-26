
#include <iostream>
#include <fstream>
#include <cctype>
#include <iomanip>
#include <cwchar>
#include <clocale>
using namespace std;

int main(int argc, char *argv[])
{

    if (argc > 3)
    {
        cerr << "Usage: ./mywc [-c|-l|-w|-m] [filename]\n";
        return 1;
    }

    string option = "default";
    string filename;

    if (argc == 1)
    {
        // Read from stdin with default options
    }
    else if (argc == 2)
    {
        string arg = argv[1];
        // cout<<arg<<"asfd"<<endl;

        if (arg[0] == '-')
        {
            option = arg;
            // Read from stdin
        }
        else
        {
            filename = arg;
        }
    }
    else if (argc == 3)
    {
        option = argv[1];
        filename = argv[2];
    }
    else
    {
        cerr << "Invalid arguments\n";
        return 1;
    }

    istream *input;
    ifstream file;

    if (filename.empty())
    {
        input = &cin;
    }
    else
    {
        file.open(filename, ios::binary);

        if (!file.is_open())
        {
            cerr << "Cannot open file\n";
            return 1;
        }

        input = &file;
    }

    const int BUFFER_SIZE = 4096;
    char buffer[BUFFER_SIZE];

    long long byteCount = 0;
    long long lineCount = 0;
    long long wordCount = 0;
    long long charCount = 0;
    bool inWord = false;

    setlocale(LC_ALL, "");
    mbstate_t state = {};
    wchar_t wc;

    while (input->read(buffer, BUFFER_SIZE) || input->gcount() > 0)
    {
        byteCount += input->gcount();

        streamsize bytesRead = input->gcount();
        for (streamsize i = 0; i < bytesRead;)
        {
            size_t remaining = bytesRead - i;
            size_t result = mbrtowc(&wc, buffer + i, remaining, &state);
            if (buffer[i] == '\n')
            {
                lineCount++;
            }
            if (iswspace(wc))
            {
                inWord = false;
            }
            else if (!inWord)
            {
                inWord = true;
                wordCount++;
            }
            if (result == (size_t)-1)
            {
                // Invalid multibyte sequence
                cerr << "Invalid multibyte sequence\n";
                return 1;
            }
            else if (result == (size_t)-2)
            {
                // Incomplete multibyte sequence
                // handle this across buffer boundaries next.
                break;
            }
            else if (result == 0)
            {
                // Null character
                charCount++;
                i++;
            }
            else
            {
                charCount++;
                i += result;
            }
        }
    }
    if (option == "-c")
        cout << setw(8) << byteCount;
    else if (option == "-l")
        cout << setw(8) << lineCount;
    else if (option == "-w")
        cout << setw(8) << wordCount;
    else if (option == "-m")
        cout << setw(8) << charCount;
    else if (option == "default")
        cout << setw(8) << lineCount
             << setw(8) << wordCount
             << setw(8) << byteCount;

    if (!filename.empty())
        cout << " " << filename;

    cout << '\n';
    file.close();

    return 0;
}
