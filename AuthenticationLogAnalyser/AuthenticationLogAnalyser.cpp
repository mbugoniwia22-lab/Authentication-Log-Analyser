#include <iostream>
#include <fstream>
#include <string>
using namespace std;
int main()
{
// Open the log file
    ifstream file("authentication_logs.csv");
    if (!file.is_open())
    {
        cout << "Error Could not open log file" << "\n";
        return 1;
    }
 string line;
 string username;
 string status;
 string users[100];
 int failedAttempts[100] = { 0 };
 int userCount = 0;
 int totalAttempts = 0;
 int successfulLogins = 0;
 int failedLogins = 0;
 // Skip heading
    getline(file, line);

    // Read the log file
    while (getline(file, line))
    {
        int position = line.find(',');
        if (position == -1)
        {
            continue;
        }
        username = line.substr(0, position);
        status = line.substr(position + 1);
        if (status == "Success")
        {
            successfulLogins++;
            totalAttempts++;
        }
        else if (status == "Failed")
        {
            failedLogins++;
            totalAttempts++;

// Check if username already exists
            int found = -1;
            for (int i = 0; i < userCount; i++)
            {
                if (users[i] == username)
                {
                    found = i;
                    break;
                }
            }
// Add new username or increase failed attempt
            if (found == -1)
            {
                users[userCount] = username;
                failedAttempts[userCount] = 1;
                userCount++;
            }
            else
            {
                failedAttempts[found]++;
            }
        }
    }

    file.close();

 // Display login summary
    cout << "\n=== AUTHENTICATION LOG ANALYSER ===\n";

    cout << "\nTotal Login Attempts " << totalAttempts;
    cout << "\nSuccessful Logins " << successfulLogins;
    cout << "\nFailed Logins " << failedLogins;

// Display failed attempts
    cout << "\n\n=== FAILED LOGIN ATTEMPTS ===\n";

    for (int i = 0; i < userCount; i++)
    {
        cout << users[i] << ": "
            << failedAttempts[i] << " failed attempts\n";
    }
 // Check for suspicious activity
    cout << "\n== SECURITY ALERTS ==\n";
    bool suspiciousActivity = false;
    for (int i = 0; i < userCount; i++)
    {
        if (failedAttempts[i] >= 5)
        {
            cout << "[ALERT] " << users[i]
                << " has " << failedAttempts[i]
                << " failed login attempts.\n";

            suspiciousActivity = true;
        }
    }

    if (suspiciousActivity == false)
    {
        cout << "No suspicious login activity detected\n";
    }
cout << "\nAnalysis completed successfully\n";
return 0;
}
