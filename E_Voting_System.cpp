#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <set>
#include <iomanip>
using namespace std;

class Election
{
protected:
    map<int, string> candidates;
    map<string, int> results;
    map<string, string> voters;
    set<string> votedNIDs;

public:
    Election()
    {
        loadCandidates();
        loadVoters();
        loadVoted();
        countVotes();
    }

    void loadCandidates()
    {
        ifstream file("candidate.txt");
        int id;
        string name;
        while (file >> id)
        {
            getline(file, name);
            if (!name.empty() && name[0] == ' ') name.erase(0, 1);
            candidates[id] = name;
            results[name] = 0;
        }
        file.close();
    }

    void loadVoters()
    {
        ifstream file("voters.txt");
        string nid, name;
        while (file >> nid)
        {
            getline(file, name);
            if (!name.empty() && name[0] == ' ') name.erase(0, 1);
            voters[nid] = name;
        }
        file.close();
    }

    void loadVoted()
    {
        ifstream file("voted.txt");
        string nid;
        while (file >> nid)
        {
            votedNIDs.insert(nid);
        }
        file.close();
    }

    void saveVoted()
    {
        ofstream file("voted.txt");
        for (const auto &nid : votedNIDs)
        {
            file << nid << "\n";
        }
        file.close();
    }

    void saveVotes()
    {
        ofstream file("votes.txt");
        for (auto &r : results)
        {
            file << r.first << " " << r.second << endl;
        }
        file.close();
    }

    void voterPanel()
    {
        string nid;
        cout << "\nEnter your NID Number: ";
        cin >> nid;

        if (voters.count(nid) == 0)
        {
            cout << "Invalid NID! Access Denied.\n";
            return;
        }

        if (votedNIDs.count(nid) > 0)
        {
            cout << "Sorry, you have already voted. Multiple votes are not allowed.\n";
            return;
        }

        cout << "Welcome, " << voters[nid] << " !\n";
        cout << "\nCandidates List\n";
        cout << "--------------------------\n";
        for (auto &c : candidates)
            cout << c.first << ". " << c.second << endl;

        cout << "\nEnter your choice: ";
        int choice;
        cin >> choice;

        if (candidates.count(choice) > 0)
        {
            results[candidates[choice]]++;
            saveVotes();

            votedNIDs.insert(nid);
            saveVoted();

            cout << "Thank you, " << voters[nid]
                 << ". Your vote for " << candidates[choice] << " has been recorded.\n";
        }
        else
        {
            cout << "Invalid candidate choice!\n";
        }
    }

    void countVotes()
    {
        for (auto &r : results) r.second = 0;

        ifstream file("votes.txt");
        string line;
        while (getline(file, line))
        {
            size_t pos = line.rfind(' ');
            if (pos == string::npos) continue;

            string name = line.substr(0, pos);
            int count = stoi(line.substr(pos + 1));

            if (results.count(name) > 0)
                results[name] = count;
        }
        file.close();
    }

    void showResults()
    {
        countVotes();
        cout << "\n--- Election Results ---\n";
        cout << "----------------------------\n";
        for (auto &c : results)
        {
            cout << setw(15) << left << c.first << " : " << c.second << " votes\n";
        }
    }

    friend void totalVoters(Election &e);
};


class Admin : public Election
{
private:
    string password = "shefa";

public:
    bool access()
    {
        string pass;
        while (true)
        {
            cout << "Enter Admin Password: ";
            cin >> pass;
            if (pass == password)
            {
                cout << "Access Granted!\n";
                int choice;
                while (true)
                {
                    cout << "\n--- Admin Panel ---\n";
                    cout << "1. Show Results\n";
                    cout << "2. Show Total Voters\n";
                    cout << "0. Exit Program\n";
                    cout << "Enter choice: ";
                    cin >> choice;

                    if (choice == 1)
                    {
                        showResults();
                    }
                    else if (choice == 2)
                    {
                        totalVoters(*this);
                    }
                    else if (choice == 0)
                    {
                        return false;
                    }
                    else
                    {
                        cout << "Invalid option!\n";
                    }
                }
            }
            else
            {
                cout << "Wrong password! Try again.\n";
            }
        }
    }
};

// =================== Friend Function ===================
void totalVoters(Election &e)
{
    cout << "\nTotal Registered Voters: " << e.voters.size() << endl;
}

int main()
{
    Election el;
    Admin admin;

    while (true)
    {
        cout << "\n============================\n";
        cout << "       E-Voting System       \n";
        cout << "============================\n";
        cout << "1. Voter Panel\n";
        cout << "2. Admin Panel\n";
        cout << "----------------------------\n";
        cout << "Enter choice: ";
        int choice;
        cin >> choice;

        if (choice == 1)
        {
            el.voterPanel();
        }
        else if (choice == 2)
        {
            bool cont = admin.access();
            if (!cont) break;
        }
        else
        {
            cout << "Invalid option\n";
        }
    }
    return 0;
}
