#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ctype.h>
#include <chrono>
#include <thread>
#include <limits>
using namespace std;

// Encrypts a string using a custom hashing-like algorithm.
// Result is a 63-character string.
string encrypt(string s)
{
    int i = 0;
    int n = s.size();
    string ans;
    int mod = 1234;
    int sum = 0;
    // Loop to generate characters for the encrypted string.
    while (ans.size() <= 64)
    {
        sum += (int)s[i];
        sum %= mod;
        char c = sum % 128;
        if (isgraph(c)) // Append only printable characters.
            ans += tolower(c);
        i = ((i + 1) % n); // Update index based on current character, wrapping around.
    }
    int j = 0;
    while (i < n)
    {
        sum += (int)s[i];
        sum %= mod;
        char c = sum % 128;
        if (isgraph(c)) // Append only printable characters.
        {
            ans[j] = tolower(c);
            j = (j + 1) % 65;
        }
        i++;
    }
    return ans.substr(1, 64); // Return 63 characters, skipping the first one generated.
}

// Checks if the next 64 characters in the file stream match string 'a'.
bool check_str(fstream &file, string a)
{
    char c;
    int i;
    for (i = 0; i < 64; i++)
    {
        file.get(c);
        if (c != a[i])
        {
            return false; // Mismatch found.
        }
    }
    file.clear(); // Clear stream error flags (e.g., eof).
    return true;  // All characters matched.
}

// Searches for an encrypted 'name' in the file by checking at fixed intervals.
int check_name(fstream &file, string name)
{
    // Assumes records are of a fixed size (131 bytes including delimiters/newlines).
    for (int i = 0; !file.eof(); i++)
    {
        char c;
        file.seekg(i * 131);       // Move to the start of a potential record.
        if (check_str(file, name)) // Check for the name.
            return i;              // Name found.
    }
    file.clear(); // Clear stream error flags.
    return -1;    // Name not found.
}

// Checks if the password 'pass' (encrypted) matches in the file,
// assuming the file pointer is right after a matched username and a space.
bool check_pass(fstream &file, string pass)
{
    file.get();                // Skip the space delimiter between username and password.
    if (check_str(file, pass)) // Check for the password.
    {
        return true; // Password matches.
    }
    file.clear(); // Clear stream error flags.
    return false; // Password does not match.
}

// Clears the console screen.
void clearScreen()
{
#ifdef _WIN32
    system("cls"); // Windows command.
#else
    system("clear"); // Unix-like command.
#endif
}

// Pauses execution for a specified number of milliseconds.
void sleepMs(int ms)
{
    this_thread::sleep_for(chrono::milliseconds(ms));
}

// Cleans the input stream (cin), handling errors and discarding leftover input.
void clean_input()
{
    if (cin.fail()) // If previous cin operation failed.
    {
        cout << "\n  [ERROR] Invalid input. Please enter a number." << endl;
        cin.clear(); // Clear error flags.
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard remaining buffer.
    cout << endl;
}

// Rebuilds "something.txt" by removing lines marked with 'A' and duplicates.
void build_database()
{
    fstream file("something.txt"); // Open for reading.
    vector<string> s;              // To store unique, valid lines.
    string temp;

    while (getline(file >> ws, temp))
    {
        // Read line, skip leading whitespace.
        if (!temp.empty() && temp[0] != 'A') // Keep non-empty lines not marked for deletion.
            s.push_back(temp);
    }
    file.close();

    ofstream build("something.txt"); // Open for writing (overwrites existing file).
    for (auto &i : s)                // Write unique, valid lines back.
    {
        build << i << '\n';
    }
    build.clear();
    build.close();
}

// Main display and interaction loop for the user management system.
void display(bool cleanup = false) // 'cleanup' true if database may need rebuilding on exit.
{

    clearScreen();
    fstream file;
    int n = -1;

    // --- Menu Display ---
    cout << "\n\n";
    cout << "  .---------------------------------------." << endl;
    cout << "  |        User Management System         |" << endl;
    cout << "  '---------------------------------------'" << endl;
    cout << "  | Options:                              |" << endl;
    cout << "  |                                       |" << endl;
    cout << "  |   [1] Login                           |" << endl;
    cout << "  |   [2] Register New User               |" << endl;
    cout << "  |   [3] Change Password                 |" << endl;
    cout << "  |   [4] Delete User                     |" << endl;
    cout << "  |   [5] Exit                            |" << endl;
    cout << "  |                                       |" << endl;
    cout << "  `---------------------------------------'" << endl;
    cout << "  > Enter your choice: ";

    cin >> n;
    clean_input(); // Handle potential bad input.

    if (n == 1) // Login
    {
        cout << "  o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o" << endl;
        cout << "  > Initiating Login Process..." << endl;
        cout << "  o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o" << endl;
        cout << "  > Enter username: ";
        string a;
        getline(cin >> ws, a);
        cout << "  > Enter password: ";
        string b;
        getline(cin >> ws, b);
        cout << "  > Verifying credentials ";
        for (int i = 0; i < 5; ++i)
        {
            cout << "." << flush;
            sleepMs(200);
        }
        cout << " " << endl;

        file.open("something.txt"); // Open for reading.
        if (!file.is_open())
        {
            cerr << "\n  [ERROR] Could not open file 'something.txt'!\n"
                 << endl;
        }
        else
        {
            if (check_name(file, encrypt(a)) != -1 && check_pass(file, encrypt(b)))
            { // Verify credentials.
                cout << "  [ Status ] -> Login successful!" << endl;
            }
            else
                cout << "  [ Status ] -> Login failed: Invalid username or password." << endl;
        }
        cout << "  o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o-o" << endl;
    }
    else if (n == 2) // Register New User
    {
        cout << "  +---+---+---+---+---+---+---+---+---+---+" << endl;
        cout << "  > Starting New User Registration..." << endl;
        cout << "  +---+---+---+---+---+---+---+---+---+---+" << endl;
        cout << "  > Enter desired username: ";
        string a;
        getline(cin >> ws, a);
        cout << "  > Enter desired password: ";
        string b;
        getline(cin >> ws, b);

        file.open("something.txt", ios::in | ios::out | ios::app); // Open for read/write/append.
        if (!file.is_open())
        {
            cerr << "\n  [ERROR] Could not open file 'something.txt'!\n"
                 << endl;
        }
        else
        {
            if (check_name(file, encrypt(a)) == -1)
            { // Check if username is available.
                cout << "  > Username '" << a << "' available. Registering ";
                for (int i = 0; i < 5; ++i)
                {
                    cout << "-" << flush;
                    sleepMs(200);
                }
                cout << ">" << endl;
                file.clear();                                    // Clear EOF from check_name if it reached end.
                file.seekp(0);                                   // Go to end to append.
                file << encrypt(a) << " " << encrypt(b) << '\n'; // Add new user.
                cout << "  [ Status ] -> Registration successful!" << endl;
            }
            else
            {
                cout << "  [ Status ] -> Registration failed: Username '" << a << "' already exists." << endl;
            }
        }
        cout << "  +---+---+---+---+---+---+---+---+---+---+" << endl;
    }
    else if (n == 3) // Change Password
    {
        cout << "  x=x=x=x=x=x=x=x=x=x=x=x=x=x=x=x=x=x=x=x" << endl;
        cout << "  > Initiating Password Change..." << endl;
        cout << "  x=x=x=x=x=x=x=x=x=x=x=x=x=x=x=x=x=x=x=x" << endl;
        cout << "  > Enter username: ";
        string a;
        getline(cin >> ws, a);
        cout << "  > Enter current password: ";
        string b;
        getline(cin >> ws, b);

        file.open("something.txt"); // Open for read/write.
        if (!file.is_open())
        {
            cerr << "\n  [ERROR] Could not open file 'something.txt'!\n"
                 << endl;
        }
        else
        {
            int line = -1;
            if ((line = check_name(file, encrypt(a))) != -1 && check_pass(file, encrypt(b)))
            { // Verify credentials.
                cout << "  [ Status ] -> Verification successful. Proceeding." << endl;
                cout << "  > Enter new password: ";
                string c;
                getline(cin >> ws, c);
                cout << "  > Updating password ";
                string frames[] = {"[   ]", "[*  ]", "[** ]", "[***]"};
                for (const auto &frame : frames)
                {
                    cout << frame << flush;
                    sleepMs(300);
                    cout << "\b\b\b\b\b";
                }
                cout << "     " << endl;

                // Seek back to overwrite the old password.
                // Current position is after the password (64 chars).
                file.seekp(line * 131 + 65); // Position put pointer at start of old password.
                file << encrypt(c);          // Overwrite with new password.
                cout << "  [ Status ] -> Password changed successfully!" << endl;
            }
            else
            {
                cout << "  [ Status ] -> Password change failed: Invalid username or current password." << endl;
            }
        }
        file.close();
        cout << "  x=x=x=x=x=x=x=x=x=x=x=x=x=x=x=x=x=x=x=x" << endl;
    }
    else if (n == 4) // Delete User
    {
        fstream file("something.txt"); // Open for read/write.
        cout << "  +---+---+---+---+---+---+---+---+---+---+" << endl;
        cout << "  > Starting User Deletion..." << endl;
        cout << "  +---+---+---+---+---+---+---+---+---+---+" << endl;
        cout << "  > Enter username: ";
        string a;
        getline(cin >> ws, a);
        cout << "  > Enter password: ";
        string b;
        getline(cin >> ws, b);
        int line = -1;
        if ((line = check_name(file, encrypt(a))) != -1 && check_pass(file, encrypt(b)))
        {                 // Verify credentials.
            file.clear(); // Clear EOF flags.
            // Seek back to the beginning of the current record to mark it.
            // Assumes record is user(64) + space(1) + pass(64) + newline(s).
            // Original code's -130 implies total record length including start of user.
            file.seekp(line * 131); // Seek to start of user record.
            file << 'A';            // Mark record by writing 'A' at its start.
            cout << "  [ Status ] -> Deletion successful!" << endl;
            cleanup = true; // Flag for database rebuild on exit.
        }
        else
        {
            cout << "  [ Status ] -> Deletion failed: Invalid username or password." << endl;
        }
        file.clear();
        if (file.is_open())
        {
            file.close();
        }
    }
    else if (n == 5) // Exit
    {
        if (cleanup)
        { // If a user was "deleted" (marked with 'A').
            build_database();
        }
        cout << "\n  [INFO] Exiting session." << endl;
        return; // End recursive calls to display().
    }
    else // Invalid menu option
    {
        cout << "\n  [ ALERT ] > Invalid option. Please choose 1, 2, 3, 4, or 5." << endl;
        cout << "  -------------------------------" << endl;
    }

    if (file.is_open())
    { // Close file if opened by options 1, 2, or 3.
        file.close();
    }

    cout << "Press Enter to continue..." << flush;
    cin.get(); // Wait for user.

    display(cleanup); // Recursive call to show menu again.
}

// Program entry point.
int main(int argc, char const *argv[])
{
    display();
    // fstream file("something.txt");
    // string s;
    // while (getline(file >> ws, s))
    // {
    //     cout << s.size()
    //          << " ";
    // }
    return 0;
}